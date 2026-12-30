#pragma once

#include <madjson.h>
#include <string>
#include <memory>

template <typename T>
void add_field(json::JsonObject& obj, std::string key, T val)
{
    if constexpr (std::is_same_v<T, std::nullptr_t>)
    {
        obj.fields.emplace(std::move(key), std::make_unique<json::JsonValue<std::nullptr_t>>(nullptr));
    }
    else if constexpr (std::is_convertible_v<T, std::string_view>)
    {
        obj.fields.emplace(std::move(key), std::make_unique<json::JsonValue<std::string>>(std::string(std::move(val))));
    }
    else if constexpr (std::is_arithmetic_v<T> && !std::is_same_v<T, bool>)
    {
        obj.fields.emplace(std::move(key), std::make_unique<json::JsonValue<double>>(static_cast<double>(val)));
    }
    else { obj.fields.emplace(std::move(key), std::make_unique<json::JsonValue<T>>(std::move(val))); }
}
