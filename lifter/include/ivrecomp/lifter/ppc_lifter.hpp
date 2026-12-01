#pragma once

#include <array>
#include <cstdint>
#include <string>
#include <string_view>

namespace ivrecomp::lifter
{

struct PpcContext
{
    std::array<std::uint64_t, 32> gpr{};
    std::array<double, 32> fpr{};
    std::array<std::array<std::uint32_t, 4>, 128> vpr{};
    std::uint32_t cr{};
    std::uint32_t xer{};
    std::uint64_t lr{};
    std::uint64_t ctr{};
};

enum class PpcOpcode
{
    addi,
    addis,
    ori,
    oris
};

struct PpcInstruction
{
    PpcOpcode opcode{};
    std::uint8_t target{};
    std::uint8_t source{};
    std::uint16_t immediate{};
};

struct PpcDecodeResult
{
    PpcInstruction instruction{};
    std::string error;

    [[nodiscard]] explicit operator bool() const noexcept
    {
        return error.empty();
    }
};

[[nodiscard]] PpcDecodeResult decode_ppc_instruction(
    std::uint32_t instruction);

[[nodiscard]] std::string emit_cpp(
    const PpcInstruction& instruction,
    std::string_view context_name = "ctx");

} // namespace ivrecomp::lifter
