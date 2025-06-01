#ifndef RECEIPT_HPP
#define RECEIPT_HPP

#include "enums.hpp"
#include "time.hpp"
#include "time_of_day.hpp"

class Receipt {
private:
  ETicketType type;
  unsigned cost;
  TimeOfDay entry_time;
  TimeOfDay end_time;
  bool is_discounted;

public:
  Receipt(ETicketType type, unsigned cost, TimeOfDay entry_time, bool is_discounted);

  ETicketType get_type() const;
  void set_type(ETicketType type);

  unsigned get_cost() const;
  void set_cost(unsigned cost);

  TimeOfDay get_entry_time() const;
  void set_entry_time(TimeOfDay entry_time);

  Time get_duration() const;
  void set_duration(Time duration);

  bool get_is_discounted() const;
  void set_is_discounted(bool is_discounted);

  std::string to_string() const;

  Time get_duration_for_ticket_type(ETicketType type);
};

#endif
