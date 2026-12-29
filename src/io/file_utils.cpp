#include "file_utils.hpp"

#include <stdexcept>
#include <fstream>

namespace fs = std::filesystem;

namespace io
{
std::vector<fs::path> get_files_with_extension(const fs::path& dir, std::string_view extension, const bool recursive)
{
    std::vector<fs::path> files;

    if (!fs::exists(dir) || !fs::is_directory(dir))
        return files;

    auto collect = [&](auto&& iterator)
    {
        for (const auto& entry : iterator)
        {
            if (fs::is_regular_file(entry) && entry.path().extension() == extension)
                files.push_back(entry);
        }
    };

    if (recursive) { collect(fs::recursive_directory_iterator(dir, fs::directory_options::skip_permission_denied)); }
    else { collect(fs::directory_iterator(dir)); }

    return files;
}

void save_file(const std::filesystem::path& path, std::string_view text)
{
    if (path.has_parent_path())
    {
        fs::create_directories(path.parent_path());
    }

    std::ofstream file(path, std::ios::binary);
    if (!file)
    {
        throw std::runtime_error("Failed to open file for writing: " + path.string());
    }

    file.write(text.data(), static_cast<std::streamsize>(text.size()));

    if (!file)
    {
        throw std::runtime_error("Failed while writing to file: " + path.string());
    }
}

std::string load_file(const std::filesystem::path& path)
{
    std::ifstream file(path, std::ios::binary | std::ios::ate);

    if (!file)
    {
        throw std::runtime_error("Failed to open file for reading: " + path.string());
    }

    const auto size = file.tellg();
    if (size < 0)
    {
        throw std::runtime_error("Failed to determine size of file: " + path.string());
    }

    std::string content(size, '\0');
    file.seekg(0, std::ios::beg);

    if (!content.empty() && !file.read(content.data(), size))
    {
        throw std::runtime_error("Failed while reading file: " + path.string());
    }

    return content;
}
}
