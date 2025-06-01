#include "enums.hpp"
#include <string>
#include <stdexcept> 

std::string skill_level_to_string(SkillLevel level) {
    switch (level) {
        case SkillLevel::BEGINNER: return "beginner";
        case SkillLevel::BASIC: return "basic";
        case SkillLevel::ADVANCED: return "advanced";
        case SkillLevel::EXPERT: return "expert";
        default: return "unknown";
    }
}

SkillLevel string_to_skill_level(const std::string& level_str) {
    if (level_str == "beginner") return SkillLevel::BEGINNER;
    if (level_str == "basic") return SkillLevel::BASIC;
    if (level_str == "advanced") return SkillLevel::ADVANCED;
    if (level_str == "expert") return SkillLevel::EXPERT;
    throw std::invalid_argument("Invalid SkillLevel string: " + level_str);
}
