#ifndef CONFIG_HPP
#define CONFIG_HPP

#include <filesystem>
#include <memory>
#include "json_fwd.hpp"
#include "instructor.hpp"

class Config
{
    private:
        std::unique_ptr<nlohmann::json> json_root;

    public:
        explicit Config(const std::filesystem::path &config_path);

        unsigned get_instructor_count() const;
        Instructor get_instructor(unsigned index) const;
};

#endif
