#pragma once
#include <filesystem>
#include <vector>

namespace io
{
[[nodiscard]] std::vector<std::filesystem::path> get_files_with_extension(
    const std::filesystem::path& dir, std::string_view extension, bool recursive = false);

void save_file(const std::filesystem::path& path, std::string_view text);
[[nodiscard]] std::string read_file(const std::filesystem::path& path);
}
