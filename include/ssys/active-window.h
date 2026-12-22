#pragma once

#include <cstdint>
#include <optional>
#include <string>

namespace sys {

struct WindowInfo {
    uint64_t pid = 0;           // ID процесса (PID)
    std::string app_name;       // Имя исполняемого файла (например, "code.exe" или "firefox")
    std::string title;          // Заголовок окна
};

// Возвращает информацию об активном окне или std::nullopt, если окно не определено
std::optional<WindowInfo> get_active_window();

} // namespace sys
