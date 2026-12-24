#include <cstdint>
#include "Circle.hpp"

void Circle::draw(sf::RenderTarget& target) const
{
    if (!visible)
        return;

    sf::CircleShape shape(radius);
    shape.setOrigin({radius, radius});
    shape.setPosition({x, y});
    shape.setFillColor(sf::Color(
        static_cast<std::uint8_t>(rgb[0] * 255.f),
        static_cast<std::uint8_t>(rgb[1] * 255.f),
        static_cast<std::uint8_t>(rgb[2] * 255.f)));
    target.draw(shape);
}
