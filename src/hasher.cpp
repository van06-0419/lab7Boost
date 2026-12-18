#include "bayan/hasher.hpp"

#include <boost/crc.hpp>                       // boost::crc_32_type (CRC32)
#include <boost/uuid/detail/md5.hpp>            // boost::uuids::detail::md5 (MD5)
#include <cstdint>
#include <stdexcept>

namespace bayan {

namespace {

// CRC32 → 4 байта, big-endian.
// CRC32 摘要：4 字节，大端序。
Digest crc32Digest(const void* data, std::size_t len) {
    boost::crc_32_type crc;
    crc.process_bytes(data, len);

    const std::uint32_t v = crc.checksum();
    Digest d(4, '\0');
    d[0] = static_cast<char>((v >> 24) & 0xFF);
    d[1] = static_cast<char>((v >> 16) & 0xFF);
    d[2] = static_cast<char>((v >> 8) & 0xFF);
    d[3] = static_cast<char>(v & 0xFF);
    return d;
}

// MD5 → 16 байт, big-endian.
// MD5 摘要：16 字节，大端序。
Digest md5Digest(const void* data, std::size_t len) {
    boost::uuids::detail::md5 md5;
    md5.process_bytes(data, len);

    // digest_type — массив из 4 uint32 (см. boost/uuid/detail/md5.hpp)
    // digest_type 为 4 个 uint32 组成的数组
    boost::uuids::detail::md5::digest_type digest;
    md5.get_digest(digest);

    Digest d;
    d.reserve(16);
    for (std::size_t i = 0; i < 4; ++i) {
        const std::uint32_t v = digest[i];
        d.push_back(static_cast<char>((v >> 24) & 0xFF));
        d.push_back(static_cast<char>((v >> 16) & 0xFF));
        d.push_back(static_cast<char>((v >> 8) & 0xFF));
        d.push_back(static_cast<char>(v & 0xFF));
    }
    return d;
}

} // namespace

Hasher::Hasher(const std::string& name) : name_(name) {
    if (name_ != "crc32" && name_ != "md5") {
        throw std::invalid_argument("unsupported hash: " + name_ +
                                    " (use crc32 or md5) / 不支持的哈希算法");
    }
}

Digest Hasher::hashBlock(const void* data, std::size_t len) const {
    if (name_ == "md5") {
        return md5Digest(data, len);
    }
    return crc32Digest(data, len);
}

} // namespace bayan
