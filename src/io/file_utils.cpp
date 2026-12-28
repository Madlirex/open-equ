#include "file_utils.hpp"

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

    if (recursive)
    {
        collect(fs::recursive_directory_iterator(dir, fs::directory_options::skip_permission_denied));
    }
    else
    {
        collect(fs::directory_iterator(dir));
    }

    return files;
}
}
