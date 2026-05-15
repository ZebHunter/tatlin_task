#ifndef TAPE_FORMAT_HPP
#define TAPE_FORMAT_HPP

#include <bit>
#include <cstdint>
#include <cstring>

namespace tape_format {

inline std::uint32_t bswap32(std::uint32_t x) {
    return ((x & 0x000000FFu) << 24) | ((x & 0x0000FF00u) << 8) | ((x & 0x00FF0000u) >> 8) |
           ((x & 0xFF000000u) >> 24);
}

inline std::int32_t from_le(const char bytes[4]) {
    std::uint32_t u{};
    std::memcpy(&u, bytes, 4);
    if constexpr (std::endian::native != std::endian::little) {
        u = bswap32(u);
    }
    return static_cast<std::int32_t>(u);
}

inline void to_le(const std::int32_t value, char bytes[4]) {
    std::uint32_t u = static_cast<std::uint32_t>(value);
    if constexpr (std::endian::native != std::endian::little) {
        u = bswap32(u);
    }
    std::memcpy(bytes, &u, 4);
}

}

#endif
