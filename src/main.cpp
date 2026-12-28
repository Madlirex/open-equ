#include <string>
#include <iostream>
#include "ast/expression.hpp"
#include "io/file_utils.hpp"

int main()
{
    std::string dir = "data/";
    for (const auto& path : io::get_files_with_extension(dir, ".json"))
    {
        std::cout << path;
    }
    return 0;
}
