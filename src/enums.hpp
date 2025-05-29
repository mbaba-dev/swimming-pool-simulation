#ifndef ENUMS_HPP
#define ENUMS_HPP

#include <string> 

enum SkillLevel
{
    BEGINNER, BASIC, ADVANCED, EXPERT
};

std::string skill_level_to_string(SkillLevel level);
SkillLevel string_to_skill_level(const std::string& level_str);

#endif
