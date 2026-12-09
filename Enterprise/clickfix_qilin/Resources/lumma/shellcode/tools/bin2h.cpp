#include <filesystem>
#include <fstream>
#include <string_view>
#include <span>
#include <vector>
#include <format>
#include <print>
#include <iostream>
#include <map>

std::vector<std::byte> read_file(const std::filesystem::path& path) {
    std::basic_ifstream<std::byte> file{ path, std::ios::binary };
    if (!file.is_open()) {
        std::println(stderr, "Error: Could not open binary file {}", path.string());
        exit(EXIT_FAILURE);
    }
    return std::vector<std::byte>{
        std::istreambuf_iterator<std::byte>{file},
        std::istreambuf_iterator<std::byte>{}
    };
}

std::wstring read_template(const std::filesystem::path& path) {
    std::wifstream file{ path };
    if (!file.is_open()) {
        std::println(stderr, "Error: Could not open template file {}", path.string());
        exit(EXIT_FAILURE);
    }
    return std::wstring{
        std::istreambuf_iterator<wchar_t>{file},
        std::istreambuf_iterator<wchar_t>{}
    };
}

void write_file(const std::wstring& content, const std::filesystem::path& path) {
    std::wofstream outfile{ path };
    try {
        outfile << content;
    }
    catch (const std::exception& e) {
        std::println("Failed to write to output file: {}", e.what());
        exit(EXIT_FAILURE);
    }
}

// Generates raw hex content strings
std::wstring format_bytes_to_string(std::span<std::byte> bytes) {
    constexpr const wchar_t* format = L"{:#04x},";
    size_t bytes_size = bytes.size_bytes();
    std::wstring formatted;

    if (bytes_size == 0) return L"0x00";

    size_t lines = bytes_size / 15;
    formatted.reserve((bytes_size * 5) + lines);

    for (size_t i = 0; i < bytes.size(); ++i) {
        formatted += std::format(format, std::to_integer<uint8_t>(bytes[i]));
        if (0 == ((i + 1) % 15)) {
            formatted += L'\n';
        }
    }

    while (!formatted.empty() && (formatted.back() == L'\n' || formatted.back() == L',')) {
        formatted.pop_back();
    }
    return formatted;
}

// In-place substring replacement utility
void replace_all(std::wstring& str, const std::wstring& from, const std::wstring& to) {
    if (from.empty()) return;
    size_t start_pos = 0;
    while ((start_pos = str.find(from, start_pos)) != std::wstring::npos) {
        str.replace(start_pos, from.length(), to);
        start_pos += to.length();
    }
}

int main(int argc, char* argv[]) {
    // Expected arguments: bin2h.exe -t [template] -o [output] -i [bin1] [prefix1] -i [bin2] [prefix2] ...
    std::filesystem::path template_path;
    std::filesystem::path output_path;
    std::map<std::wstring, std::pair<size_t, std::wstring>> replacements;

    for (int i = 1; i < argc; ++i) {
        std::string_view arg(argv[i]);
        if (arg == "-t" && i + 1 < argc) {
            template_path = std::filesystem::absolute(argv[++i]);
        } else if (arg == "-o" && i + 1 < argc) {
            output_path = std::filesystem::absolute(argv[++i]);
        } else if (arg == "-i" && i + 2 < argc) {
            auto bin_path = std::filesystem::absolute(argv[++i]);
            std::string prefix_str(argv[++i]);
            std::wstring prefix(prefix_str.begin(), prefix_str.end());

            auto bytes = read_file(bin_path);
            replacements[prefix] = { bytes.size(), format_bytes_to_string(bytes) };
        }
    }

    if (template_path.empty() || output_path.empty()) {
        std::println(stderr, "Usage: {} -t [template] -o [output] -i [bin1] [prefix1] [-i [bin2] [prefix2] ...]", argv[0]);
        return EXIT_FAILURE;
    }

    auto header_content = read_template(template_path);

    // Apply token substitutions directly to the loaded template text
    for (const auto& [prefix, data] : replacements) {
        std::wstring size_token = prefix + L"_SIZE";
        std::wstring data_token = prefix + L"_DATA";

        replace_all(header_content, size_token, std::to_wstring(data.first));
        replace_all(header_content, data_token, data.second);
    }

    write_file(header_content, output_path);
    return EXIT_SUCCESS;
}
