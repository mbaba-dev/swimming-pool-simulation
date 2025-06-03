#include <fstream>
#include <stdexcept>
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

Employee Config::get_employee(const std::string &type, unsigned index) const
{
    auto emp_json = (*json_root)["employees"][type][index];
    if (!emp_json.is_object())
        throw std::runtime_error("Failed to load an employee from the config file");

    if (!emp_json["name"].is_string())
        throw std::runtime_error("Failed to load employee name");
    if (!emp_json["hourly_rate_cents"].is_number_unsigned())
        throw std::runtime_error("Failed to load employee hourly rate");
    if (!emp_json["working_hours"][0].is_string() || !emp_json["working_hours"][1].is_string())
        throw std::runtime_error("Failed to load employee working hours");

    Employee emp(emp_json["name"].get<std::string>(), emp_json["hourly_rate_cents"].get<unsigned>());
    emp.set_working_hours(
        emp_json["working_hours"][0].get<std::string>(),
        emp_json["working_hours"][1].get<std::string>()
    );
    return emp;
}

unsigned Config::get_instructor_count() const
{
    if (!(*json_root)["employees"]["instructors"].is_array())
        throw std::runtime_error("Failed to load instructors from the config file");
    return (*json_root)["employees"]["instructors"].size();
}

Instructor Config::get_instructor(unsigned index) const
{
    auto emp = get_employee("instructors", index);

    auto max_clients = (*json_root)["employees"]["instructors"][index]["max_instructed_clients"];
    if (!max_clients.is_number_unsigned())
        throw std::runtime_error("Failed to load instructor max clients");

    return Instructor(emp, max_clients.get<unsigned>());
}

unsigned Config::get_lifeguard_count() const
{
    if (!(*json_root)["employees"]["lifeguards"].is_array())
        throw std::runtime_error("Failed to load lifeguards from the config file");
    return (*json_root)["employees"]["lifeguards"].size();
}

Lifeguard Config::get_lifeguard(unsigned index) const
{
    return Lifeguard(get_employee("lifeguards", index));
}

unsigned Config::get_cashier_count() const
{
    if (!(*json_root)["employees"]["cashiers"].is_array())
        throw std::runtime_error("Failed to load cashiers from the config file");
    return (*json_root)["employees"]["cashiers"].size();
}

Cashier Config::get_cashier(unsigned index) const
{
    return Cashier(get_employee("cashiers", index));
}

Attraction Config::get_attraction(const std::string &type, unsigned index) const
{
    auto attr_json = (*json_root)["attractions"][type][index];
    if (!attr_json.is_object())
        throw std::runtime_error("Failed to load an attraction from the config file");

    if (!attr_json["name"].is_string())
        throw std::runtime_error("Failed to load attraction name");
    if (!attr_json["capacity"].is_number_unsigned())
        throw std::runtime_error("Failed to load attraction capacity");
    if (!attr_json["working_hours"][0].is_string() || !attr_json["working_hours"][1].is_string())
        throw std::runtime_error("Failed to load attraction working hours");

    Attraction attraction(attr_json["name"].get<std::string>(), attr_json["capacity"].get<unsigned>());
    attraction.set_working_hours(
        attr_json["working_hours"][0].get<std::string>(),
        attr_json["working_hours"][1].get<std::string>()
    );

    return attraction;
}

unsigned Config::get_track_count() const
{
    if (!(*json_root)["attractions"]["tracks"].is_array())
        throw std::runtime_error("Failed to load tracks from the config file");
    return (*json_root)["attractions"]["tracks"].size();
}

Track Config::get_track(unsigned index) const
{
    Attraction base = get_attraction("tracks", index);

    auto skill_level_json = (*json_root)["attractions"]["tracks"][index]["required_skill_level"];
    if (!skill_level_json.is_string())
        throw std::runtime_error("Failed to load track required skill level");

    std::string skill_level_str = skill_level_json.get<std::string>();
    auto skill_level = string_to_skill_level(skill_level_str);

    return Track(base, skill_level);
}

unsigned Config::get_slide_count() const
{
    if (!(*json_root)["attractions"]["slides"].is_array())
        throw std::runtime_error("Failed to load slides from the config file");
    return (*json_root)["attractions"]["slides"].size();
}

Slide Config::get_slide(unsigned index) const
{
    return Slide(get_attraction("slides", index));
}

unsigned Config::get_sauna_count() const
{
    if (!(*json_root)["attractions"]["saunas"].is_array())
        throw std::runtime_error("Failed to load saunas from the config file");
    return (*json_root)["attractions"]["saunas"].size();
}

Sauna Config::get_sauna(unsigned index) const
{
    return Sauna(get_attraction("saunas", index));
}

unsigned Config::get_jaccuzi_count() const
{
    if (!(*json_root)["attractions"]["jaccuzis"].is_array())
        throw std::runtime_error("Failed to load jaccuzis from the config file");
    return (*json_root)["attractions"]["jaccuzis"].size();
}

Jaccuzi Config::get_jaccuzi(unsigned index) const
{
    return Jaccuzi(get_attraction("jaccuzis", index));
}

std::map<std::string, float> Config::get_prob_map() const
{
    const std::string elements[] = {
        "new_client",
        "client_discount",
        "track_first_selection",
        "attraction_first_selection"
    };

    std::map<std::string, float> prob_map;

    for (auto &str : elements)
    {
        auto json = (*json_root)["settings"]["probabilities"][str];
        if (!json.is_number_float())
            throw std::runtime_error("Failed to load settings from config");
        prob_map[str] = json.get<float>();
    }

    return prob_map;
}

std::map<std::string, Time> Config::get_time_map() const
{
    const std::string elements[] = {
        "opening",
        "closing",
        "attraction_min",
        "attraction_max",
        "cashier_min",
        "cashier_max"
    };

    std::map<std::string, Time> time_map;

    for (auto &str : elements)
    {
        auto json = (*json_root)["settings"]["times"][str];
        if (!json.is_string())
            throw std::runtime_error("Failed to load settings from config");
        time_map[str] = Time(json.get<std::string>());
    }

    return time_map;
}
