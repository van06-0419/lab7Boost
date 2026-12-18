cmake_minimum_required(VERSION 3.10)
project(bayan CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Поиск Boost: заголовки и библиотека filesystem.
# Подсказки: переменная окружения BOOST_ROOT, симлинки Homebrew
# (Apple Silicon / Intel), стандартные пути Linux.
# 查找 Boost：头文件与 filesystem 库。
# 提示路径：BOOST_ROOT 环境变量、Homebrew 软链接（Apple Silicon / Intel）、Linux 标准路径。
set(BOOST_ROOT_HINTS
    ${BOOST_ROOT}
    $ENV{BOOST_ROOT}
    /opt/homebrew/opt/boost
    /opt/homebrew
    /usr/local/opt/boost
    /usr/local
    /usr
)

find_path(BOOST_INCLUDE_DIR
    NAMES boost/version.hpp
    HINTS ${BOOST_ROOT_HINTS}
    PATH_SUFFIXES include
)

find_library(BOOST_FILESYSTEM_LIB
    NAMES boost_filesystem
    HINTS ${BOOST_ROOT_HINTS}
    PATH_SUFFIXES lib
)

# Запасной поиск: версионированные .so/.dylib без симлинка разработки
# 回退查找：无开发符号链接的版本号动态库
if(NOT BOOST_FILESYSTEM_LIB AND BOOST_INCLUDE_DIR)
    get_filename_component(BOOST_PREFIX "${BOOST_INCLUDE_DIR}" DIRECTORY)
    file(GLOB BOOST_FILESYSTEM_LIB
        "${BOOST_PREFIX}/lib/libboost_filesystem.so*"
        "${BOOST_PREFIX}/lib/libboost_filesystem.dylib*"
        "/usr/lib/x86_64-linux-gnu/libboost_filesystem.so*"
        "/usr/local/lib/libboost_filesystem.so*"
    )
endif()

if(NOT BOOST_INCLUDE_DIR)
    message(FATAL_ERROR
        "Boost headers not found. Install Boost before building:\n"
        "  macOS (Homebrew):  brew install boost\n"
        "  Ubuntu / Debian:   sudo apt install libboost-filesystem-dev\n"
        "Alternatively set BOOST_ROOT to your Boost prefix,\n"
        "e.g. -DBOOST_ROOT=/opt/homebrew/opt/boost.\n"
        "未找到 Boost 头文件，请先安装：macOS 执行 brew install boost；"
        "或通过 -DBOOST_ROOT 指定 Boost 安装前缀。")
endif()

if(NOT BOOST_FILESYSTEM_LIB)
    message(FATAL_ERROR
        "Boost.Filesystem library not found alongside ${BOOST_INCLUDE_DIR}.\n"
        "Install Boost.Filesystem: macOS  brew install boost;  "
        "Ubuntu  sudo apt install libboost-filesystem-dev.")
endif()

add_executable(bayan
    src/main.cpp
    src/hasher.cpp
    src/scanned_file.cpp
    src/scanner.cpp
    src/finder.cpp
)

target_include_directories(bayan PRIVATE include ${BOOST_INCLUDE_DIR})
target_link_libraries(bayan PRIVATE ${BOOST_FILESYSTEM_LIB})
