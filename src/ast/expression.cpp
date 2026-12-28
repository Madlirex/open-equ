#include "expression.hpp"
#include <string>
#include <utility>
#include <madjson.h>
#include "../json/json_helpers.hpp"

namespace ast
{
using namespace json;

//region Non-Op

constexpr double Literal::evaluate() const { return value; }
std::string Literal::to_string() const { return std::to_string(value); }
std::unique_ptr<JsonNode> Literal::to_json() const { return std::make_unique<JsonValue<double>>(value); }

//endregion

}
