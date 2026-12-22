#include "ssys/active-window.h"
#include <chrono>
#include <iostream>
#include <thread>

int main() {
    while (true) {
        if (auto win = sys::get_active_window()) {
            std::cout << "[" << win->pid << "] " << win->app_name << " — " << win->title << '\n';
        } else {
            std::cout << "Нет активного окна\n";
        }
        std::this_thread::sleep_for(std::chrono::seconds(2));
    }
}
