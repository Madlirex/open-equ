#pragma once
#include <filesystem>
#include <vector>

namespace io
{
[[nodiscard]] std::vector<std::filesystem::path> get_files_with_extension(
    const std::filesystem::path& dir, std::string_view extension, bool recursive = false);
}
