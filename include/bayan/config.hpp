#ifndef BAYAN_CONFIG_HPP
#define BAYAN_CONFIG_HPP

#include <boost/filesystem.hpp>
#include <cstdint>
#include <string>
#include <vector>

namespace bayan {

// Конфигурация утилиты, заполняется из аргументов командной строки.
// 工具配置：由命令行参数填充。
struct Config {
    // Сканируемые директории (может быть несколько)
    // 待扫描目录（可多个）
    std::vector<boost::filesystem::path> dirs;

    // Директории, исключённые из сканирования (может быть несколько)
    // 排除目录（可多个）
    std::vector<boost::filesystem::path> excludes;

    // Уровень рекурсии; 0 — только указанная директория, без вложенных
    // 递归深度；0 = 仅扫描当前目录，不进入子目录
    int depth = 0;

    // Минимальный размер файла (сравнение строго «больше»; по умолчанию 1 байт)
    // 最小文件大小（严格大于；默认 1 字节）
    std::uintmax_t min_size = 1;

    // Маски имён файлов (регистронезависимые); пустой список = '*' (все файлы)
    // 文件名掩码（不区分大小写）；空列表 = '*'（全部文件）
    std::vector<std::string> masks;

    // Размер блока S, которым читаются файлы, в байтах
    // 文件读取块大小 S（字节）
    std::size_t block_size = 1024;

    // Алгоритм хэширования H: "crc32" | "md5"
    // 哈希算法 H：crc32 | md5
    std::string hash_name = "crc32";
};

} // namespace bayan

#endif // BAYAN_CONFIG_HPP
