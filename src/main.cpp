#include <spdlog/spdlog.h>

#include <ivrecomp/lifter/xex2.hpp>

#include <cstdint>
#include <fstream>
#include <iostream>
#include <iterator>
#include <string>
#include <vector>

namespace
{

[[nodiscard]] bool read_file(
    const std::string& path,
    std::vector<std::uint8_t>& bytes)
{
    std::ifstream input(path, std::ios::binary);
    if (!input)
    {
        std::cerr << "Unable to open input file: " << path << '\n';
        return false;
    }

    char value{};
    while (input.get(value))
    {
        bytes.push_back(static_cast<std::uint8_t>(
            static_cast<unsigned char>(value)));
    }
    if (!input.eof())
    {
        std::cerr << "Failed while reading input file: " << path << '\n';
        return false;
    }

    return true;
}

int inspect_xex(const std::string& path)
{
    std::vector<std::uint8_t> bytes;
    if (!read_file(path, bytes))
    {
        return 1;
    }

    const ivrecomp::lifter::Xex2ParseResult result =
        ivrecomp::lifter::parse_xex2(bytes);
    if (!result)
    {
        std::cerr << "XEX2 parse error: " << result.error << '\n';
        return 1;
    }

    const ivrecomp::lifter::Xex2Header& header = *result.header;
    std::cout << "XEX2 metadata parsed successfully\n"
              << "Module flags: 0x" << std::hex << header.module_flags << '\n'
              << "PE data offset: 0x" << header.pe_data_offset << '\n'
              << "Security info offset: 0x" << header.security_info_offset << '\n'
              << "Optional header count: " << std::dec
              << header.optional_headers.size() << '\n';
    if (const auto entry_point =
            header.optional_header(ivrecomp::lifter::xex2_entry_point_header))
    {
        std::cout << "Entry point: 0x" << std::hex << *entry_point << '\n';
    }
    if (const auto image_base =
            header.optional_header(ivrecomp::lifter::xex2_image_base_header))
    {
        std::cout << "Image base: 0x" << std::hex << *image_base << '\n';
    }
    std::cout << "Payload decrypt/decompression is not implemented yet.\n";
    return 0;
}

} // namespace

int main(int argc, char** argv)
{
    if (argc == 3 && std::string(argv[1]) == "inspect-xex")
    {
        return inspect_xex(argv[2]);
    }
    if (argc != 1)
    {
        std::cerr << "Usage: ivrecomp [inspect-xex <path-to-user-supplied-xex>]\n";
        return 2;
    }

    spdlog::info("IVRecomp build pipeline initialized.");
    return 0;
}
