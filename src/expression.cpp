#include "expression.hpp"
#include <string>
#include <madjson.h>

namespace ast
{
using namespace json;

double Literal::evaluate() const { return value; }
std::string Literal::to_string() const { return std::to_string(value); }
std::unique_ptr<JsonNode> Literal::to_json() const { return std::make_unique<JsonValue<double>>(value); }

double Symbol::evaluate() const {  }
}
