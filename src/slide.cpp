#include <format>
#include "slide.hpp"

Slide::Slide(const Attraction &attr) : Attraction(attr) {}

std::string Slide::to_string() const
{
    return std::format("Slide {}", Attraction::to_string());
}
