#include "enums.hpp"
#include <string>
#include <stdexcept> 

std::string skill_level_to_string(SkillLevel level) {
    switch (level) {
        case BEGINNER: return "beginner";
        case BASIC: return "basic";
        case ADVANCED: return "advanced";
        case EXPERT: return "expert";
        default: return "unknown";
    }
}

SkillLevel string_to_skill_level(const std::string& level_str) {
    if (level_str == "beginner") return BEGINNER;
    if (level_str == "basic") return BASIC;
    if (level_str == "advanced") return ADVANCED;
    if (level_str == "expert") return EXPERT;
    throw std::invalid_argument("Invalid SkillLevel string: " + level_str);
}
