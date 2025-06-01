#include "client.hpp"
#include "enums.hpp" 
#include <sstream>
#include "attraction.hpp"
#include "time.hpp"
#include "time_of_day.hpp"

Client::Client(std::string first_name, std::string last_name, bool discount_eligibility, const std::string& skill_level_str)
    : first_name(first_name),
      last_name(last_name),
      discount_eligibility(discount_eligibility),
      skill_level(string_to_skill_level(skill_level_str)),
      receipt(ETicketType::TICKET_1H, 0, TimeOfDay(0), false),
      current_attraction(nullptr),
      needs_intervention(false),
      attraction_entry_time(TimeOfDay(0)),
      time_left(Time(0)) {}

const std::string &Client::get_first_name() const {
    return first_name;
}

void Client::set_first_name(const std::string &first_name) {
    this->first_name = first_name;
}

const std::string &Client::get_last_name() const {
    return last_name;
}

void Client::set_last_name(const std::string &last_name) {
    this->last_name = last_name;
}

bool Client::get_discount_eligibility() const {
    return discount_eligibility;
}

void Client::set_discount_eligibility(bool discount_eligibility) {
    this->discount_eligibility = discount_eligibility;
}

SkillLevel Client::get_skill_level() const {
    return skill_level;
}

void Client::set_skill_level(const std::string& skill_level_str) {
    skill_level = string_to_skill_level(skill_level_str);
}

const std::vector<const Attraction*> &Client::get_attraction_preferences() const {
    return attraction_preferences;
}

void Client::set_attraction_preferences(const std::vector<const Attraction*> &attraction_preferences) {
    this->attraction_preferences = attraction_preferences;
}

const Receipt &Client::get_receipt() const {
    return receipt;
}

void Client::set_receipt(const Receipt &receipt) {
    this->receipt = receipt;
}

const Attraction* Client::get_current_attraction() const {
    return current_attraction;
}

void Client::set_current_attraction(const Attraction* current_attraction) {
    this->current_attraction = current_attraction;
}

bool Client::get_needs_intervention() const {
    return needs_intervention;
}

void Client::set_needs_intervention(bool needs_intervention) {
    this->needs_intervention = needs_intervention;
}

Time Client::get_time_left() const {
    return time_left;
}

void Client::set_time_left(Time time_left) {
    this->time_left = time_left;
}

TimeOfDay Client::get_attraction_entry_time() const {
    return attraction_entry_time;
}

void Client::set_attraction_entry_time(TimeOfDay attraction_entry_time) {
    this->attraction_entry_time = attraction_entry_time;
}

void Client::remove_current_attraction() {
    current_attraction = nullptr;
}

std::string Client::to_string() const {
    std::stringstream ss;
    ss << "CLIENT: " << first_name << " " << last_name
       << ", Discount Eligible: " << (discount_eligibility ? "Yes" : "No")
       << ", Skill Level: " << skill_level_to_string(skill_level);
    if (current_attraction != nullptr) {
        ss << ", Current Attraction: " << current_attraction->get_name();
    } else {
        ss << ", Current Attraction: None";
    }
    return ss.str();
}
