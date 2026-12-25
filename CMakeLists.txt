# ============================================
# ИНСТРУКЦИЯ ПО СБОРКЕ
# ============================================
# Первый раз (настройка)
# cd build
# cmake ..

# Каждый раз при изменении кода
# make              # собрать
# ./prog            # запустить

# Если что-то пошло не так или хочешь чистую сборку
# make clean-all    # удалить всё
# make              # пересобрать с нуля

# пересборка (очистка + сборка)
# make rebuild

# ============================================
# НАСТРОЙКИ ПРОЕКТА
# ============================================
cmake_minimum_required(VERSION 3.10)

# Имя проекта. Указываем C и CXX, так как проект поддерживает оба языка
project(my_project C CXX)  

# Генерация compile_commands.json (нужно для автодополнения в IDE/clangd)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)  

# Стандарты языков
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)

# Добавляем предупреждения и отладочную информацию
add_compile_options(-Wall -Wextra -g)

# ============================================
# СБОРКА ИСХОДНИКОВ
# ============================================
# Автоматически найдет все .cpp и .c файлы в папке src
file(GLOB CPP_SOURCES "src/*.cpp" "src/utils/*.cpp" ) # "src/ssys/*.cpp"
file(GLOB C_SOURCES   "src/*.c" "src/utils/*.c" ) # "src/ssys/*.c"

# Объединяем списки
set(ALL_SOURCES ${CPP_SOURCES} ${C_SOURCES})

# Создаем исполняемый файл с именем 'prog'
add_executable(prog ${ALL_SOURCES})

# Подключаем папку include, чтобы код видел заголовочные файлы
target_include_directories(prog PRIVATE include)

# Подключаем стандартную математическую библиотеку C (полезна для вычислений)
target_link_libraries(prog PRIVATE m)

# Подключаем платформозависимый код и системные библиотеки для модуля sys
# if(WIN32)
#     # add ....
# elseif(UNIX AND NOT APPLE)
#     find_package(X11 REQUIRED)
#     target_sources(prog PRIVATE src/ssys/active-window-linux.cpp)
#     target_link_libraries(prog PRIVATE ${X11_LIBRARIES})
# endif()

# ============================================
# КАСТОМНЫЕ ЦЕЛИ (ОЧИСТКА И ПЕРЕСБОРКА)
# ============================================

# Удалить всё в папке build
add_custom_target(clean-all
    COMMAND ${CMAKE_COMMAND} -E remove_directory ${CMAKE_BINARY_DIR}/*
    COMMENT "Очистка всех скомпилированных файлов..."
)

# Удалить только исполняемый файл
add_custom_target(clean-prog
    COMMAND ${CMAKE_COMMAND} -E remove ${CMAKE_BINARY_DIR}/prog
    COMMENT "Удаление только исполняемого файла prog..."
)

# Полная пересборка
add_custom_target(rebuild
    COMMAND ${CMAKE_COMMAND} --build ${CMAKE_BINARY_DIR} --target clean-all
    COMMAND ${CMAKE_COMMAND} --build ${CMAKE_BINARY_DIR}
    COMMENT "Полная пересборка проекта..."
)