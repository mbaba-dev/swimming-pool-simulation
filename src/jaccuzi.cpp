#include <format>
#include "jaccuzi.hpp"

Jaccuzi::Jaccuzi(const Attraction &attr) : Attraction(attr) {}

std::string Jaccuzi::to_string() const
{
    return std::format("Jaccuzi {}", Attraction::to_string());
}
