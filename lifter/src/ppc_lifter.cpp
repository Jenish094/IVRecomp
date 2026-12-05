#include <ivrecomp/lifter/ppc_lifter.hpp>

#include <sstream>

namespace ivrecomp::lifter
{
namespace
{

[[nodiscard]] std::uint8_t field5(std::uint32_t instruction, unsigned shift) noexcept
{
    return static_cast<std::uint8_t>((instruction >> shift) & 0x1FU);
}

} // namespace

PpcDecodeResult decode_ppc_instruction(std::uint32_t instruction)
{
    const std::uint8_t primary_opcode = static_cast<std::uint8_t>(instruction >> 26U);
    PpcOpcode opcode{};
    switch (primary_opcode)
    {
    case 14U:
        opcode = PpcOpcode::addi;
        break;
    case 15U:
        opcode = PpcOpcode::addis;
        break;
    case 24U:
        opcode = PpcOpcode::ori;
        break;
    case 25U:
        opcode = PpcOpcode::oris;
        break;
    default:
        return {.instruction = {}, .error = "unsupported PowerPC primary opcode"};
    }

    return {
        .instruction = {
            .opcode = opcode,
            .target = field5(instruction, 21U),
            .source = field5(instruction, 16U),
            .immediate = static_cast<std::uint16_t>(instruction & 0xFFFFU)},
        .error = {}};
}

std::string emit_cpp(
    const PpcInstruction& instruction,
    std::string_view context_name)
{
    std::ostringstream output;
    switch (instruction.opcode)
    {
    case PpcOpcode::addi:
        output << context_name << ".gpr[" << static_cast<unsigned>(instruction.target)
               << "] = (";
        if (instruction.source == 0U)
        {
            output << "0ULL";
        }
        else
        {
            output << context_name << ".gpr["
                   << static_cast<unsigned>(instruction.source) << ']';
        }
        output << " + static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int16_t>("
               << instruction.immediate << "U))));";
        break;
    case PpcOpcode::addis:
        output << context_name << ".gpr[" << static_cast<unsigned>(instruction.target)
               << "] = (";
        if (instruction.source == 0U)
        {
            output << "0ULL";
        }
        else
        {
            output << context_name << ".gpr["
                   << static_cast<unsigned>(instruction.source) << ']';
        }
        output << " + (static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int16_t>("
               << instruction.immediate << "U))) << 16U);";
        break;
    case PpcOpcode::ori:
        output << context_name << ".gpr[" << static_cast<unsigned>(instruction.source)
               << "] = " << context_name << ".gpr["
               << static_cast<unsigned>(instruction.target) << "] | "
               << instruction.immediate << "ULL;";
        break;
    case PpcOpcode::oris:
        output << context_name << ".gpr[" << static_cast<unsigned>(instruction.source)
               << "] = " << context_name << ".gpr["
               << static_cast<unsigned>(instruction.target) << "] | ("
               << instruction.immediate << "ULL << 16U);";
        break;
    }

    return output.str();
}

} // namespace ivrecomp::lifter
