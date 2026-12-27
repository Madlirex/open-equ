#include <iostream>
#include <fstream>
#include <sstream>
#include <tokenizer.hpp>
#include <vector>
#include <madjson.h>

int main()
{
    std::ifstream file("sources/test.json");
    if (!file.is_open())
    {
        std::cerr << "Could not open sources/test.json" << std::endl;
        return 1;
    }

    std::ostringstream buffer;
    buffer << file.rdbuf();
    std::string source = buffer.str();
    auto jsn = json::parse(source);
    std::cout << jsn->to_string();
}