#ifndef CONFIG_HPP
#define CONFIG_HPP

#include <filesystem>
#include <memory>
#include "json.hpp"
#include "instructor.hpp"
#include "lifeguard.hpp"
#include "cashier.hpp"

class Config
{
    private:
        std::unique_ptr<nlohmann::json> json_root;

        Employee get_employee(const std::string &type, unsigned index) const;

    public:
        explicit Config(const std::filesystem::path &config_path);

        unsigned get_instructor_count() const;
        Instructor get_instructor(unsigned index) const;

        unsigned get_lifeguard_count() const;
        Lifeguard get_lifeguard(unsigned index) const;

        unsigned get_cashier_count() const;
        Cashier get_cashier(unsigned index) const;
};

#endif
