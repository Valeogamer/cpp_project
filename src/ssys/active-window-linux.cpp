#include "ssys/active-window.h"

#include <X11/Xatom.h>
#include <X11/Xlib.h>
#include <fstream>

namespace sys {

namespace {

// RAII-обертка, чтобы соединение с X-сервером закрывалось автоматически
class XDisplayGuard {
    Display* display_ = nullptr;
public:
    XDisplayGuard() : display_(XOpenDisplay(nullptr)) {}
    ~XDisplayGuard() {
        if (display_) XCloseDisplay(display_);
    }
    Display* get() const { return display_; }
    explicit operator bool() const { return display_ != nullptr; }
};

std::string get_process_name(uint64_t pid) {
    if (pid == 0) return {};
    std::ifstream comm_file("/proc/" + std::to_string(pid) + "/comm");
    std::string name;
    if (comm_file.is_open()) {
        std::getline(comm_file, name);
    }
    return name;
}

} // namespace

std::optional<WindowInfo> get_active_window() {
    XDisplayGuard display;
    if (!display) {
        return std::nullopt;
    }

    Window root = DefaultRootWindow(display.get());
    Atom net_active_window = XInternAtom(display.get(), "_NET_ACTIVE_WINDOW", True);
    Atom net_wm_name = XInternAtom(display.get(), "_NET_WM_NAME", True);
    Atom net_wm_pid = XInternAtom(display.get(), "_NET_WM_PID", True);
    Atom utf8_string = XInternAtom(display.get(), "UTF8_STRING", True);

    Atom actual_type;
    int actual_format;
    unsigned long nitems = 0, bytes_after = 0;
    unsigned char* prop = nullptr;

    // 1. Получаем ID активного окна
    if (XGetWindowProperty(display.get(), root, net_active_window, 0, 1, False, XA_WINDOW,
                           &actual_type, &actual_format, &nitems, &bytes_after, &prop) != Success || !prop) {
        return std::nullopt;
    }

    Window active_win = *reinterpret_cast<Window*>(prop);
    XFree(prop);

    if (active_win == None) {
        return std::nullopt;
    }

    WindowInfo info;

    // 2. Заголовок окна
    if (XGetWindowProperty(display.get(), active_win, net_wm_name, 0, 1024, False, utf8_string,
                           &actual_type, &actual_format, &nitems, &bytes_after, &prop) == Success && prop) {
        info.title = reinterpret_cast<char*>(prop);
        XFree(prop);
    }

    // 3. PID и имя процесса
    if (XGetWindowProperty(display.get(), active_win, net_wm_pid, 0, 1, False, XA_CARDINAL,
                           &actual_type, &actual_format, &nitems, &bytes_after, &prop) == Success && prop) {
        info.pid = *reinterpret_cast<unsigned long*>(prop);
        XFree(prop);
        info.app_name = get_process_name(info.pid);
    }

    return info;
}

} // namespace sys
