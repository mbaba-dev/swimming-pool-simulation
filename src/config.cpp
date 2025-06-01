#include <fstream>
#include <stdexcept>
#include "json.hpp"
#include "config.hpp"

Config::Config(const std::filesystem::path &config_path)
    : json_root(std::make_unique<nlohmann::json>())
{
    std::ifstream file(config_path);
    if (!file.is_open()) {
        throw std::runtime_error("Failed to open config file: " + config_path.string());
    }
    file >> *json_root;
}