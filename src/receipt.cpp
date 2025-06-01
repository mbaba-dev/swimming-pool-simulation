#include "receipt.hpp"
#include "time.hpp"

Receipt::Receipt(ETicketType type, unsigned cost, Time entry_time, bool is_discounted)
  : type(type), cost(cost), entry_time(entry_time), end_time(entry_time), is_discounted(is_discounted) {
    unsigned duration = get_duration_for_ticket_type_in_ticks(type);
    unsigned entry_ticks = entry_time.get_time_in_ticks();
    unsigned max_duration = working_hours_end - entry_ticks;
    if (type == ETicketType::TICKET_DAY) {
      duration = max_duration;
    } else if (duration > max_duration) {
      duration = max_duration;
    }
    end_time.set_time(entry_ticks + duration);
}

ETicketType Receipt::get_type() const {
  return type;
}

void Receipt::set_type(ETicketType type) {
  this->type = type;
}

unsigned Receipt::get_cost() const {
  return cost;
}

void Receipt::set_cost(unsigned cost) {
  this->cost = cost;
}

Time Receipt::get_entry_time() const {
  return entry_time;
}

void Receipt::set_entry_time(Time entry_time) {
  this->entry_time = entry_time;
}

unsigned Receipt::get_duration_in_ticks() const {
  return end_time.get_time_in_ticks() - entry_time.get_time_in_ticks();
}

void Receipt::set_duration_in_ticks(unsigned duration) {
  end_time = Time(entry_time.get_time_in_ticks() + duration);
}

bool Receipt::get_is_discounted() const {
  return is_discounted;
}

void Receipt::set_is_discounted(bool is_discounted) {
  this->is_discounted = is_discounted;
}

std::string Receipt::to_string() const {
  std::string duration_str;
  if (type == ETicketType::TICKET_DAY) {
    duration_str = "all-day ticket";
  } else {
    unsigned total_minutes = get_duration_in_ticks() * tick_length;
    unsigned hours = total_minutes / 60;
    duration_str = std::to_string(hours) + " hours";
  }

  std::string discount_str = is_discounted ? "discounted" : "normal";

  unsigned zloty = cost / 100;
  unsigned groszy = cost % 100;

  std::string price_str = std::to_string(zloty) + "," + (groszy < 10 ? "0" : "") + std::to_string(groszy) + " zł";

  std::string receipt_str = "\n===START OF RECEIPT===\n";
  receipt_str += "entry time: " + entry_time.to_string() + "\n";
  receipt_str += "time of leaving: " + end_time.to_string() + "\n";
  receipt_str += "duration: " + duration_str + "\n";
  receipt_str += discount_str + " ticket\n";
  receipt_str += "price: " + price_str + "\n";
  receipt_str += "====END OF RECEIPT====\n";

  return receipt_str;
}

unsigned Receipt::get_duration_for_ticket_type_in_ticks(ETicketType type) {
  switch (type) {
    case ETicketType::TICKET_1H:
      return 1 * 60 / tick_length;
    case ETicketType::TICKET_2H:
      return 2 * 60 / tick_length;
    case ETicketType::TICKET_3H:
      return 3 * 60 / tick_length;
    case ETicketType::TICKET_DAY:
      return working_hours_end - working_hours_start;
    default:
      return 0;
  }
}
