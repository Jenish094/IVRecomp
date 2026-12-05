#include <catch2/catch_test_macros.hpp>

#include <ivrecomp/lifter/ppc_lifter.hpp>

#include <cstdint>

namespace
{

constexpr std::uint32_t encode_d_form(
    std::uint8_t opcode,
    std::uint8_t target,
    std::uint8_t source,
    std::uint16_t immediate)
{
    return (static_cast<std::uint32_t>(opcode) << 26U)
        | (static_cast<std::uint32_t>(target) << 21U)
        | (static_cast<std::uint32_t>(source) << 16U)
        | immediate;
}

} // namespace

TEST_CASE("PowerPC D-form integer instructions decode to C++")
{
    const auto decoded = ivrecomp::lifter::decode_ppc_instruction(
        encode_d_form(14U, 3U, 0U, 0xFFFFU));

    REQUIRE(decoded);
    CHECK(decoded.instruction.opcode == ivrecomp::lifter::PpcOpcode::addi);
    CHECK(decoded.instruction.target == 3U);
    CHECK(decoded.instruction.source == 0U);
    CHECK(ivrecomp::lifter::emit_cpp(decoded.instruction, "state")
          == "state.gpr[3] = (0ULL + static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int16_t>(65535U))));");
}

TEST_CASE("PowerPC lifter rejects unsupported opcodes")
{
    CHECK_FALSE(ivrecomp::lifter::decode_ppc_instruction(0U));
}
