#include "json_parser.hpp"
#include <fstream>
#include <stdexcept>

nlohmann::json JSONParser::loadFile(
    const std::string& filename)
{
    std::ifstream file(filename);

    if (!file.is_open())
    {
        throw std::runtime_error("Unable to open JSON file");
    }

    nlohmann::json data;

try
{
    file >> data;
}
catch (const nlohmann::json::parse_error& e)
{
    throw std::runtime_error(
        std::string("Invalid JSON format: ") + e.what()
    );
}

return data;
}