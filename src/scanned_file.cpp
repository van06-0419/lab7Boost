#include "bayan/scanned_file.hpp"

#include <vector>

namespace bayan {

ScannedFile::ScannedFile(boost::filesystem::path path, std::uintmax_t size,
                         const Hasher& hasher, std::size_t block_size)
    : path_(std::move(path)),
      size_(size),
      hasher_(hasher),
      block_size_(block_size),
      // Число блоков: ceil(size / S); последний блок дополняется нулями при чтении
      // 块数：ceil(size / S)；最后一块在读取时用零补齐
      block_count_(size == 0 ? 0 : (size + block_size - 1) / block_size) {}

const Digest& ScannedFile::blockHash(std::size_t index) {
    // Повторное чтение блока не требуется: берём из кеша
    // 命中缓存则不再重复读盘
    if (index >= cache_.size()) {
        cache_.push_back(readBlock(index));
    }
    return cache_[index];
}

Digest ScannedFile::readBlock(std::size_t index) {
    if (!opened_) {
        stream_.open(path_.string(), std::ios::binary);
        opened_ = true;
    }

    // Буфер заранее обнуляется: недостающие байты последнего блока
    // дополняются бинарными нулями (по условию задания).
    // 缓冲区预先填零：最后一块不足的字节用二进制零补齐（题目要求）。
    std::vector<char> buffer(block_size_, 0);

    if (stream_.is_open() && index * block_size_ < size_) {
        stream_.seekg(static_cast<std::streamoff>(index * block_size_));
        stream_.read(buffer.data(), static_cast<std::streamsize>(block_size_));
    }
    // Оставшиеся позиции buffer_ уже содержат нули / 其余位置已为零

    return hasher_.hashBlock(buffer.data(), block_size_);
}

} // namespace bayan
