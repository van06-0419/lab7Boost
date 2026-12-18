#ifndef BAYAN_SCANNER_HPP
#define BAYAN_SCANNER_HPP

#include "bayan/config.hpp"

#include <boost/filesystem.hpp>
#include <cstdint>
#include <utility>
#include <vector>

namespace bayan {

// Сбор кандидатов: регулярные файлы, подходящие по размеру, маске, глубине
// и не попадающие в исключённые директории.
// 收集候选文件：满足大小、掩码、深度要求，且不在排除目录中的普通文件。
class Scanner {
public:
    explicit Scanner(const Config& cfg);

    // Список пар (абсолютный нормализованный путь, размер в байтах)
    // 返回 (绝对规范化路径, 字节数) 列表
    std::vector<std::pair<boost::filesystem::path, std::uintmax_t>> scan() const;

private:
    // Путь исключён одной из exclude-директорий?
    // 路径是否命中某个排除目录。
    bool excluded(const boost::filesystem::path& abs) const;

    // Имя файла подходит под одну из масок (регистронезависимо)?
    // 文件名是否匹配任一掩码（不区分大小写）。
    bool matchMask(const std::string& filename) const;

    const Config& cfg_;
};

} // namespace bayan

#endif // BAYAN_SCANNER_HPP
