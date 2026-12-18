#ifndef BAYAN_SCANNED_FILE_HPP
#define BAYAN_SCANNED_FILE_HPP

#include "bayan/hasher.hpp"

#include <boost/filesystem.hpp>
#include <cstdint>
#include <fstream>
#include <vector>

namespace bayan {

// Файл с ленивым чтением блоков.
// Блок читается с диска не более одного раза и только тогда, когда он понадобился
// при сравнении; прочитанные хэши блоков кешируются.
// 惰性读取的文件：每个块最多从磁盘读取一次，且仅在比较需要时读取；
// 已计算的块哈希会被缓存。
class ScannedFile {
public:
    ScannedFile(boost::filesystem::path path, std::uintmax_t size,
                const Hasher& hasher, std::size_t block_size);

    const boost::filesystem::path& path() const { return path_; }
    std::uintmax_t size() const { return size_; }
    std::size_t blockCount() const { return block_count_; }

    // Хэш блока № index; при необходимости блок читается с диска и кешируется.
    // 获取第 index 块的哈希；必要时读盘并写入缓存。
    const Digest& blockHash(std::size_t index);

private:
    // Физическое чтение одного блока из файла.
    // 从文件中物理读取一个块。
    Digest readBlock(std::size_t index);

    boost::filesystem::path path_;
    std::uintmax_t size_;
    const Hasher& hasher_;
    std::size_t block_size_;
    std::size_t block_count_;

    // Кеш уже прочитанных (и прохэшированных) блоков
    // 已读取并哈希过的块缓存
    std::vector<Digest> cache_;

    std::ifstream stream_;
    bool opened_ = false;
};

} // namespace bayan

#endif // BAYAN_SCANNED_FILE_HPP
