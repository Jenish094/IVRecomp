#pragma once

#include <cstdint>
#include <optional>
#include <span>
#include <string>
#include <vector>

namespace ivrecomp::lifter
{

struct Xex2OptionalHeader
{
    std::uint32_t id{};
    std::uint32_t value{};
};

struct Xex2Header
{
    std::uint32_t module_flags{};
    std::uint32_t pe_data_offset{};
    std::uint32_t security_info_offset{};
    std::vector<Xex2OptionalHeader> optional_headers;

    [[nodiscard]] std::optional<std::uint32_t> optional_header(
        std::uint32_t id) const noexcept;
};

struct Xex2ParseResult
{
    std::optional<Xex2Header> header;
    std::string error;

    [[nodiscard]] explicit operator bool() const noexcept
    {
        return header.has_value();
    }
};

[[nodiscard]] Xex2ParseResult parse_xex2(
    std::span<const std::uint8_t> bytes);

inline constexpr std::uint32_t xex2_entry_point_header = 0x00010100U;
inline constexpr std::uint32_t xex2_image_base_header = 0x00010201U;

} // namespace ivrecomp::lifter
