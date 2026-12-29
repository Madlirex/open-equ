#include "equation_io.hpp"

#include <memory>
#include <madjson.h>

#include "file_utils.hpp"
#include "../ast/serializer.hpp"

namespace io
{
void save_document(const std::filesystem::path& path, const Document& doc)
{
    const auto obj = std::make_unique<json::JsonObject>();
    obj->fields.emplace("symbols", ast::serializer::serialize_symbols(doc.symbols));
    obj->fields.emplace("equations", ast::serializer::serialize_equations(doc.equations));
    save_file(path, obj->to_string(4));
}

Document load_document(const std::filesystem::path& path)
{
    const auto data = read_file(path);
    const auto json_data = json::parse(data);
    const auto& obj = json_data->as_object();

    auto symbols = ast::serializer::deserialize_symbols(obj["symbols"].as_array());
    auto equations = ast::serializer::deserialize_equations(obj["equations"].as_array(), symbols);
    return Document {.equations = std::move(equations), .symbols = std::move(symbols)};
}
}
