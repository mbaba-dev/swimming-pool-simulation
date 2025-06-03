#include "client.hpp"
#include "enums.hpp"
#include "attraction.hpp"
#include "instructor.hpp"
#include "random.hpp"
#include "time.hpp"
#include "time_of_day.hpp"
#include "track.hpp"
#include <algorithm>
#include <sstream>

Client::Client(std::string first_name, std::string last_name, bool discount_eligibility, const std::string& skill_level_str, std::optional<Receipt> receipt)
    : first_name(first_name),
      last_name(last_name),
      discount_eligibility(discount_eligibility),
      skill_level(string_to_skill_level(skill_level_str)),
      receipt(receipt),
      current_attraction(nullptr),
      current_instructor(nullptr),
      needs_intervention(false),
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

const std::optional<Receipt> &Client::get_receipt() const {
    return receipt;
}

void Client::set_receipt(const std::optional<Receipt> &receipt) {
    this->receipt = receipt;
}

Attraction* Client::get_current_attraction() const {
    return current_attraction;
}

void Client::set_current_attraction(Attraction* current_attraction) {
    this->current_attraction = current_attraction;
}

Instructor* Client::get_current_instructor() const
{
    return current_instructor;
}

void Client::set_current_instructor(Instructor* current_instructor)
{
    this->current_instructor = current_instructor;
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

void Client::remove_current_attraction() {
    current_attraction = nullptr;
}

void Client::remove_current_instructor() {
    current_instructor = nullptr;
}

Attraction* Client::select_attraction(const std::vector<Attraction*> &attractions)
{
    // Create a vector of attractions that can be chosen
    std::vector <Attraction*> viable_attractions;
    std::copy_if(attractions.begin(), attractions.end(), std::back_inserter(viable_attractions),
        [](const Attraction *a) {
            return (a->get_capacity() > a->get_current_clients().size());
        }
    );

    // If there are viable attractions pick a random one
    if (viable_attractions.empty()) {
        return nullptr;
    } else {
        return viable_attractions[Random::random_int(0, viable_attractions.size() - 1)];
    }
}

Track* Client::select_track(const std::vector<Track*> &tracks)
{
    // Create a vector of track that can be chosen
    auto skill_level = this->skill_level;
    std::vector <Track*> viable_tracks;
    std::copy_if(tracks.begin(), tracks.end(), std::back_inserter(viable_tracks),
        [skill_level](const Track *t) {
            return (t->get_skill_level() <= skill_level) &&
                (t->get_capacity() > t->get_current_clients().size());
        }
    );

    // If there are viable tracks pick a random one
    if (viable_tracks.empty()) {
        return nullptr;
    } else {
        return viable_tracks[Random::random_int(0, viable_tracks.size() - 1)];
    }
}

Instructor* Client::select_instructor(const std::vector<Instructor*> &instructors)
{
    // Create a vector of instructors that can be chosen
    std::vector <Instructor*> viable_instructors;
    std::copy_if(instructors.begin(), instructors.end(), std::back_inserter(viable_instructors),
        [](const Instructor *i) {
            return (i->get_max_instructed_clients() > i->get_instructed_clients().size());
        }
    );

    // If there are viable instructors pick a random one
    if (viable_instructors.empty()) {
        return nullptr;
    } else {
        return viable_instructors[Random::random_int(0, viable_instructors.size() - 1)];
    }
}

bool Client::is_ticket_expired(TimeOfDay current_time) const
{
    if (!get_receipt()) return false;
    auto time_limit = get_receipt()->get_entry_time().get_time_in_ticks() +
        get_receipt()->get_duration().get_time_in_ticks();
    return current_time.get_time_in_ticks() > time_limit;
}

void Client::update()
{
    if (time_left.get_time_in_ticks()) time_left --;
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
