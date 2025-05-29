#include "time.hpp"
#include <format>

int tick_length = 5; // length of one tick in minutes

const int working_hours_start = (0 * 60) / tick_length; // 00:00 in ticks
const int working_hours_end = (24 * 60) / tick_length;  // 24:00 in ticks

Time::Time(int ticks_from_start_of_day) {
    validate_time(ticks_from_start_of_day);
    this->ticks_from_start_of_day = ticks_from_start_of_day;
}

Time::Time(const std::string& time_str) {
    if (time_str.size() != 5 || time_str[2] != ':') {
        throw std::invalid_argument("Time string must be in format hh:mm");
    }
    unsigned hours = std::stoi(time_str.substr(0, 2));
    unsigned minutes = std::stoi(time_str.substr(3, 2));
    unsigned total_minutes = hours * 60 + minutes;
    unsigned ticks = total_minutes / tick_length;

    if (hours >= 24 || minutes >= 60) {
        throw std::invalid_argument("Malformatted time string");
    }

    validate_time(ticks);
    this->ticks_from_start_of_day = ticks;
}

void Time::set_time(int ticks_from_start_of_day) {
    validate_time(ticks_from_start_of_day);
    this->ticks_from_start_of_day = ticks_from_start_of_day;
}

void Time::set_time(const std::string& time_str) {
    if (time_str.size() != 5 || time_str[2] != ':') {
        throw std::invalid_argument("Time string must be in format hh:mm");
    }
    unsigned hours = std::stoi(time_str.substr(0, 2));
    unsigned minutes = std::stoi(time_str.substr(3, 2));
    unsigned total_minutes = hours * 60 + minutes;
    unsigned ticks = total_minutes / tick_length;

    if (hours >= 24 || minutes >= 60) {
        throw std::invalid_argument("Malformatted time string");
    }

    validate_time(ticks);
    this->ticks_from_start_of_day = ticks;
}

int Time::get_time_in_ticks() const {
    return ticks_from_start_of_day;
}

int Time::get_hours() const {
    return (ticks_from_start_of_day * tick_length) / 60;
}

int Time::get_minutes() const {
    return (ticks_from_start_of_day * tick_length) % 60;
}

std::string Time::to_string() const {
    return std::format("{:02}:{:02}", get_hours(), get_minutes());
}

void validate_time(int time) {
    if (time < working_hours_start) {
        throw std::invalid_argument("Invalid time: before working hours");
    } else if (time > working_hours_end) {
        throw std::invalid_argument("Invalid time: after working hours");
    }
}
