#include <format>
#include "sauna.hpp"

Sauna::Sauna(const Attraction &attr) : Attraction(attr) {}

std::string Sauna::to_string() const
{
    return std::format("Sauna {}", Attraction::to_string());
}
