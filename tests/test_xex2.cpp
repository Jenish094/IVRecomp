#include <catch2/catch_test_macros.hpp>

#include <ivrecomp/lifter/xex2.hpp>

#include <cstddef>
#include <cstdint>
#include <vector>

namespace
{

void write_be32(std::vector<std::uint8_t>& bytes, std::size_t offset, std::uint32_t value)
{
    bytes[offset] = static_cast<std::uint8_t>(value >> 24U);
    bytes[offset + 1U] = static_cast<std::uint8_t>(value >> 16U);
    bytes[offset + 2U] = static_cast<std::uint8_t>(value >> 8U);
    bytes[offset + 3U] = static_cast<std::uint8_t>(value);
}

std::vector<std::uint8_t> make_xex2()
{
    std::vector<std::uint8_t> bytes(0x40U);
    bytes[0] = 'X';
    bytes[1] = 'E';
    bytes[2] = 'X';
    bytes[3] = '2';
    write_be32(bytes, 0x08U, 0x30U);
    write_be32(bytes, 0x10U, 0x20U);
    write_be32(bytes, 0x14U, 2U);
    write_be32(bytes, 0x18U, ivrecomp::lifter::xex2_entry_point_header);
    write_be32(bytes, 0x1CU, 0x82000000U);
    write_be32(bytes, 0x20U, ivrecomp::lifter::xex2_image_base_header);
    write_be32(bytes, 0x24U, 0x82000000U);
    return bytes;
}

} // namespace

TEST_CASE("XEX2 parser reads header fields and optional headers")
{
    const std::vector<std::uint8_t> bytes = make_xex2();
    const ivrecomp::lifter::Xex2ParseResult result =
        ivrecomp::lifter::parse_xex2(bytes);

    REQUIRE(result);
    CHECK(result.header->pe_data_offset == 0x30U);
    CHECK(result.header->optional_headers.size() == 2U);
    CHECK(result.header->optional_header(
              ivrecomp::lifter::xex2_entry_point_header) == 0x82000000U);
    CHECK(result.header->optional_header(
              ivrecomp::lifter::xex2_image_base_header) == 0x82000000U);
}

TEST_CASE("XEX2 parser rejects invalid magic and truncated tables")
{
    std::vector<std::uint8_t> bytes = make_xex2();
    bytes[0] = 0U;
    CHECK_FALSE(ivrecomp::lifter::parse_xex2(bytes));

    bytes = make_xex2();
    write_be32(bytes, 0x14U, 100U);
    CHECK_FALSE(ivrecomp::lifter::parse_xex2(bytes));
}
