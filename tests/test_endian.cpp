#include <catch2/catch_test_macros.hpp>

#include <ivrecomp/common/endian.hpp>

#include <array>
#include <cstdint>

TEST_CASE("Big-endian loads and stores preserve integer values")
{
    std::array<std::uint8_t, 8> bytes{};

    ivrecomp::common::store_be16(bytes.data(), 0x1234U);
    CHECK(ivrecomp::common::load_be16(bytes.data()) == 0x1234U);

    ivrecomp::common::store_be32(bytes.data(), 0x12345678U);
    CHECK(ivrecomp::common::load_be32(bytes.data()) == 0x12345678U);

    ivrecomp::common::store_be64(bytes.data(), 0x0123456789ABCDEFULL);
    CHECK(ivrecomp::common::load_be64(bytes.data()) == 0x0123456789ABCDEFULL);
}

TEST_CASE("Endian conversion swaps integer byte order")
{
    CHECK(ivrecomp::common::byte_swap(std::uint16_t{0x1234U}) == 0x3412U);
    CHECK(ivrecomp::common::byte_swap(std::uint32_t{0x12345678U}) == 0x78563412U);
    CHECK(ivrecomp::common::byte_swap(std::uint64_t{0x0123456789ABCDEFULL})
          == 0xEFCDAB8967452301ULL);
}
