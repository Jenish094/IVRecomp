#pragma once

#include <bit>
#include <cstdint>
#include <type_traits>

namespace ivrecomp::common
{

[[nodiscard]] constexpr std::uint16_t byte_swap(std::uint16_t value) noexcept
{
    return static_cast<std::uint16_t>(
        (value << 8U) | (value >> 8U));
}

[[nodiscard]] constexpr std::uint32_t byte_swap(std::uint32_t value) noexcept
{
    return ((value & 0x000000FFU) << 24U)
        | ((value & 0x0000FF00U) << 8U)
        | ((value & 0x00FF0000U) >> 8U)
        | ((value & 0xFF000000U) >> 24U);
}

[[nodiscard]] constexpr std::uint64_t byte_swap(std::uint64_t value) noexcept
{
    return ((value & 0x00000000000000FFULL) << 56U)
        | ((value & 0x000000000000FF00ULL) << 40U)
        | ((value & 0x0000000000FF0000ULL) << 24U)
        | ((value & 0x00000000FF000000ULL) << 8U)
        | ((value & 0x000000FF00000000ULL) >> 8U)
        | ((value & 0x0000FF0000000000ULL) >> 24U)
        | ((value & 0x00FF000000000000ULL) >> 40U)
        | ((value & 0xFF00000000000000ULL) >> 56U);
}

template <typename Integer>
[[nodiscard]] constexpr Integer from_big_endian(Integer value) noexcept
{
    static_assert(std::is_unsigned_v<Integer>);
    static_assert(sizeof(Integer) == 2U || sizeof(Integer) == 4U || sizeof(Integer) == 8U);
    if constexpr (std::endian::native == std::endian::little)
    {
        return byte_swap(value);
    }
    return value;
}

template <typename Integer>
[[nodiscard]] constexpr Integer to_big_endian(Integer value) noexcept
{
    return from_big_endian(value);
}

[[nodiscard]] constexpr std::uint16_t load_be16(const std::uint8_t* bytes) noexcept
{
    return static_cast<std::uint16_t>(
        (static_cast<std::uint16_t>(bytes[0]) << 8U)
        | static_cast<std::uint16_t>(bytes[1]));
}

[[nodiscard]] constexpr std::uint32_t load_be32(const std::uint8_t* bytes) noexcept
{
    return (static_cast<std::uint32_t>(bytes[0]) << 24U)
        | (static_cast<std::uint32_t>(bytes[1]) << 16U)
        | (static_cast<std::uint32_t>(bytes[2]) << 8U)
        | static_cast<std::uint32_t>(bytes[3]);
}

[[nodiscard]] constexpr std::uint64_t load_be64(const std::uint8_t* bytes) noexcept
{
    return (static_cast<std::uint64_t>(load_be32(bytes)) << 32U)
        | static_cast<std::uint64_t>(load_be32(bytes + 4));
}

constexpr void store_be16(std::uint8_t* bytes, std::uint16_t value) noexcept
{
    bytes[0] = static_cast<std::uint8_t>(value >> 8U);
    bytes[1] = static_cast<std::uint8_t>(value);
}

constexpr void store_be32(std::uint8_t* bytes, std::uint32_t value) noexcept
{
    bytes[0] = static_cast<std::uint8_t>(value >> 24U);
    bytes[1] = static_cast<std::uint8_t>(value >> 16U);
    bytes[2] = static_cast<std::uint8_t>(value >> 8U);
    bytes[3] = static_cast<std::uint8_t>(value);
}

constexpr void store_be64(std::uint8_t* bytes, std::uint64_t value) noexcept
{
    store_be32(bytes, static_cast<std::uint32_t>(value >> 32U));
    store_be32(bytes + 4, static_cast<std::uint32_t>(value));
}

} // namespace ivrecomp::common
