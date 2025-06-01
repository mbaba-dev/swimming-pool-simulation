#ifndef ENUMS_HPP
#define ENUMS_HPP

#include <string> 

enum class SkillLevel
{
    BEGINNER, BASIC, ADVANCED, EXPERT
};

enum class ETicketType
{
    TICKET_1H,
    TICKET_2H,
    TICKET_3H,
    TICKET_DAY
};

std::string skill_level_to_string(SkillLevel level);
SkillLevel string_to_skill_level(const std::string& level_str);

#endif
