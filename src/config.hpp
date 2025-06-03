#ifndef CONFIG_HPP
#define CONFIG_HPP

#include <filesystem>
#include <memory>
#include "attraction.hpp"
#include "json.hpp"
#include "instructor.hpp"
#include "lifeguard.hpp"
#include "cashier.hpp"
#include "track.hpp"
#include "sauna.hpp"
#include "slide.hpp"
#include "jaccuzi.hpp"

class Config
{
    private:
        std::unique_ptr<nlohmann::json> json_root;

        Employee get_employee(const std::string &type, unsigned index) const;
        Attraction get_attraction(const std::string &type, unsigned index) const;

    public:
        explicit Config(const std::filesystem::path &config_path);

        unsigned get_instructor_count() const;
        Instructor get_instructor(unsigned index) const;

        unsigned get_lifeguard_count() const;
        Lifeguard get_lifeguard(unsigned index) const;

        unsigned get_cashier_count() const;
        Cashier get_cashier(unsigned index) const;

        unsigned get_track_count() const;
        Track get_track(unsigned index) const;

        unsigned get_slide_count() const;
        Slide get_slide(unsigned index) const;

        unsigned get_sauna_count() const;
        Sauna get_sauna(unsigned index) const;

        unsigned get_jaccuzi_count() const;
        Jaccuzi get_jaccuzi(unsigned index) const;

        std::map<std::string, float> get_prob_map() const;
        std::map<std::string, unsigned> get_time_map() const;
};

#endif
