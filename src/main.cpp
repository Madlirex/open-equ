#include <string>
#include <iostream>

#include "ast/equation.hpp"
#include "ast/expression.hpp"
#include "io/file_utils.hpp"

int main()
{
    std::string dir = "data/new.json";

    ast::Equation eq = ast::Equation(std::make_shared<ast::Literal>(3), std::make_shared<ast::Literal>(2));

    io::save_file(dir, eq.to_json()->to_string());
}
