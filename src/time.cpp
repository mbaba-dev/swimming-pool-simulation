#include "time.hpp"
#include <stdexcept>
#include <format>

Time::Time() : ticks(0) {}

Time::Time(unsigned ticks) {
    validate_time(ticks);
    this->ticks = ticks;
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
    this->ticks = ticks;
}

void Time::set_time(unsigned ticks) {
    validate_time(ticks);
    this->ticks = ticks;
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
    this->ticks = ticks;
}

unsigned Time::get_time_in_ticks() const {
    return ticks;
}

unsigned Time::get_hours() const {
    return (ticks * tick_length) / 60;
}

unsigned Time::get_minutes() const {
    return (ticks * tick_length) % 60;
}

std::string Time::to_string() const {
    return std::format("{:02}:{:02}", get_hours(), get_minutes());
}

void Time::validate_time(unsigned time) {
    if (time > ((24 * 60) / tick_length)) {
        throw std::invalid_argument("Invalid time: cannot be larger than 24:00");
    }
}

Time Time::operator++(int) {
    Time temp = *this;
    ++ticks;
    validate_time(ticks);
    return temp;
}

Time Time::operator--(int) {
    Time temp = *this;
    --ticks;
    validate_time(ticks);
    return temp;
}

bool Time::operator==(const Time& other) const {
    return ticks == other.ticks;
}

int Time::operator<=>(const Time& other) const {
    return (ticks == other.ticks) ? 0 : (ticks > other.ticks) ? 1 : -1;
}
