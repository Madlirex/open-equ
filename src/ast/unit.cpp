#include "unit.hpp"

#include <memory>
#include <madjson.h>

#include "../json/json_helpers.hpp"

namespace ast
{
std::unique_ptr<json::JsonObject> Unit::to_definition_json() const
{
    auto obj = make_definition_json("unit");
    obj->fields.emplace("in_base_units", in_base_units == nullptr
                                             ? std::make_unique<json::JsonValue<std::nullptr_t>>(nullptr)
                                             : in_base_units->to_json());
    return obj;
}
}
