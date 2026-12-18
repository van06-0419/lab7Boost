#ifndef BAYAN_FINDER_HPP
#define BAYAN_FINDER_HPP

#include "bayan/config.hpp"
#include "bayan/hasher.hpp"
#include "bayan/scanned_file.hpp"

#include <boost/filesystem.hpp>
#include <cstdint>
#include <map>
#include <memory>
#include <vector>

namespace bayan {

// Поиск дубликатов с бережным дисковым вводом-выводом.
// Сначала файлы группируются по размеру (файлы разного размера не могут быть
// дубликатами), затем внутри группы сравнение идёт лениво — по хэшам блоков.
// 最小化磁盘 I/O 的重复文件查找器：
// 先按大小分组（大小不同必不重复），组内再惰性逐块比较哈希。
class Finder {
public:
    Finder(const Config& cfg, const Hasher& hasher);

    // Добавить файл-кандидат.
    // 加入一个候选文件。
    void add(boost::filesystem::path path, std::uintmax_t size);

    // Группы дубликатов; в каждой группе не менее двух файлов,
    // элементы — полные пути.
    // 重复文件分组；每组至少两个文件，元素为完整路径。
    std::vector<std::vector<boost::filesystem::path>> duplicates() const;

private:
    // Содержимое файлов совпадает? Сравнение останавливается на первом различии.
    // 比较两文件内容是否相同；遇到第一处不同即停止。
    bool equalContent(ScannedFile& a, ScannedFile& b) const;

    const Config& cfg_;
    const Hasher& hasher_;

    std::vector<std::unique_ptr<ScannedFile>> files_;

    // Группа: представитель (индекс) и индексы всех участников
    // 分组：代表文件索引 + 全体成员索引
    struct Group {
        std::size_t rep;
        std::vector<std::size_t> members;
    };

    // Группировка по размеру файла
    // 按文件大小分组
    std::map<std::uintmax_t, std::vector<Group>> groups_by_size_;
};

} // namespace bayan

#endif // BAYAN_FINDER_HPP
