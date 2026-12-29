#include "equation_io.hpp"

#include <memory>
#include <madjson.h>
#include "../ast/serializer.hpp"

namespace io
{
void save_document(const std::filesystem::path& path, const Document& doc)
{
    auto obj = std::make_unique<json::JsonObject>();
    obj->fields.emplace("symbols", ast::serializer::serialize_symbols(doc.symbols));
    obj->fields.emplace("equations", ast::serializer::serialize_equations(doc.equations));
}
}
