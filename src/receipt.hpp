#ifndef RECEIPT_HPP
#define RECEIPT_HPP

#include "enums.hpp"
#include "time.hpp"

class Receipt {
private:
  ETicketType type;
  unsigned cost;
  Time entry_time;
  Time end_time;
  bool is_discounted;

public:
  Receipt(ETicketType type, unsigned cost, Time entry_time, bool is_discounted);

  ETicketType get_type() const;
  void set_type(ETicketType type);

  unsigned get_cost() const;
  void set_cost(unsigned cost);

  Time get_entry_time() const;
  void set_entry_time(Time entry_time);

  unsigned get_duration_in_ticks() const;
  void set_duration_in_ticks(unsigned duration);

  bool get_is_discounted() const;
  void set_is_discounted(bool is_discounted);

  std::string to_string() const;

  unsigned get_duration_for_ticket_type_in_ticks(ETicketType type);
};

#endif
