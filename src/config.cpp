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
