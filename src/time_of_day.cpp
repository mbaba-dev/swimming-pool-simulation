#include "time_of_day.hpp"
#include <stdexcept>

TimeOfDay::TimeOfDay() : Time() {}

TimeOfDay::TimeOfDay(unsigned ticks) : Time(ticks) {}

TimeOfDay::TimeOfDay(const std::string& time_str) : Time(time_str) {}

void TimeOfDay::validate_time(unsigned time) {
    if (time < working_hours_start) {
        throw std::invalid_argument("Invalid time: before working hours");
    } else if (time > working_hours_end) {
        throw std::invalid_argument("Invalid time: after working hours");
    }
}
