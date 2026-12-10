#ifndef JSON_PARSER_HPP
#define JSON_PARSER_HPP

#include <nlohmann/json.hpp>
#include <string>

class JSONParser
{
public:
    nlohmann::json loadFile(const std::string& filename);
};

#endif