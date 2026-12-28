#include "expression.hpp"
#include <string>
#include <utility>
#include <madjson.h>
#include <stdexcept>
#include "../json/json_helpers.hpp"

namespace ast
{
using namespace json;

//region Non-Op

std::shared_ptr<Expression> Expression::from_json(const JsonNode& json, const SymbolMap& symbols)
{
    if (json.type == NodeType::Number)
    {
        return std::make_shared<Literal>(json.as_value<double>());
    }

    if (json.type != NodeType::Object)
        throw std::runtime_error("Invalid JSON provided: " + json.to_string());

    auto& obj = json.as_object();

    if (obj.contains("op"))
    {
        return BinaryOp::from_json(obj, symbols);
    }
    if (obj.contains("uid"))
    {
        return Symbol::from_json(obj, symbols);
    }

    throw std::runtime_error("Invalid JSON provided: " + json.to_string());
}

constexpr double Literal::evaluate() const { return value; }
std::string Literal::to_string() const { return std::to_string(value); }
std::unique_ptr<JsonNode> Literal::to_json() const { return std::make_unique<JsonValue<double>>(value); }

//endregion

}
