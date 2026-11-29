#pragma once
#include <SFML/Graphics.hpp>

class Ship
{
private:
    sf::Texture texture;
    sf::Sprite ship;
    float speed = 800.f;
public:
    Ship();
    void reset(sf::Vector2u windowSize);
    void move(float dt, int direction, sf::Vector2u windowSize);
    void draw(sf::RenderTarget& target) const;

    sf::FloatRect getBounds() const;
};