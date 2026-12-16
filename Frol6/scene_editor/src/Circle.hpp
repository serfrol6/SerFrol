#pragma once
#include <SFML/Graphics.hpp>

class Circle
{
public:
    float x = 610.f;
    float y = 295.f;
    float radius = 42.f;
    float rgb[3] = {0.30f, 0.72f, 0.95f};
    bool visible = true;
    void draw(sf::RenderTarget& target) const;
};
