#include <ivrecomp/lifter/xex2.hpp>

#include <ivrecomp/common/endian.hpp>

#include <cstddef>
#include <iterator>

namespace ivrecomp::lifter
{
namespace
{

constexpr std::size_t xex2_fixed_header_size = 0x18U;
constexpr std::size_t xex2_optional_header_size = 8U;

} // namespace

std::optional<std::uint32_t> Xex2Header::optional_header(
    std::uint32_t id) const noexcept
{
    for (const Xex2OptionalHeader& header : optional_headers)
    {
        if (header.id == id)
        {
            return header.value;
        }
    }

    return std::nullopt;
}

Xex2ParseResult parse_xex2(std::span<const std::uint8_t> bytes)
{
    if (bytes.size() < xex2_fixed_header_size)
    {
        return {.header = std::nullopt, .error = "file is shorter than the XEX2 header"};
    }

    constexpr std::uint8_t xex2_magic[] = {'X', 'E', 'X', '2'};
    for (std::size_t index = 0; index < std::size(xex2_magic); ++index)
    {
        if (bytes[index] != xex2_magic[index])
        {
            return {.header = std::nullopt, .error = "invalid XEX2 magic"};
        }
    }

    const std::uint32_t optional_header_count =
        common::load_be32(bytes.data() + 0x14U);
    const std::size_t available_header_bytes = bytes.size() - xex2_fixed_header_size;
    if (optional_header_count > available_header_bytes / xex2_optional_header_size)
    {
        return {
            .header = std::nullopt,
            .error = "optional-header table extends beyond the file"};
    }

    Xex2Header header{
        .module_flags = common::load_be32(bytes.data() + 0x04U),
        .pe_data_offset = common::load_be32(bytes.data() + 0x08U),
        .security_info_offset = common::load_be32(bytes.data() + 0x10U),
        .optional_headers = {}};

    if (header.pe_data_offset >= bytes.size())
    {
        return {.header = std::nullopt, .error = "PE data offset is outside the file"};
    }
    if (header.security_info_offset >= bytes.size())
    {
        return {.header = std::nullopt, .error = "security information offset is outside the file"};
    }

    header.optional_headers.reserve(optional_header_count);
    for (std::uint32_t index = 0; index < optional_header_count; ++index)
    {
        const std::size_t entry_offset = xex2_fixed_header_size
            + (static_cast<std::size_t>(index) * xex2_optional_header_size);
        header.optional_headers.push_back({
            .id = common::load_be32(bytes.data() + entry_offset),
            .value = common::load_be32(bytes.data() + entry_offset + 4U)});
    }

    return {.header = std::move(header), .error = {}};
}

} // namespace ivrecomp::lifter
