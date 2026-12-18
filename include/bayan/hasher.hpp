#ifndef BAYAN_HASHER_HPP
#define BAYAN_HASHER_HPP

#include <cstddef>
#include <string>

namespace bayan {

// Результат хэширования блока — массив байт; равенство проверяется по содержимому.
// 块哈希结果：字节串；按内容比较是否相等。
using Digest = std::string;

// Обёртка над алгоритмами хэширования Boost (crc32, md5).
// 对 Boost 哈希算法（crc32、md5）的统一封装。
class Hasher {
public:
    // name: "crc32" | "md5"
    explicit Hasher(const std::string& name);

    // Вычислить H для блока data длиной len байт.
    // 计算长度为 len 的数据块的哈希值 H。
    Digest hashBlock(const void* data, std::size_t len) const;

    const std::string& name() const { return name_; }

private:
    std::string name_;
};

} // namespace bayan

#endif // BAYAN_HASHER_HPP
