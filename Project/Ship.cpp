#include <SFML/Graphics.hpp>
#include "Ship.h"

Ship::Ship()
{
    texture.loadFromFile("snowman.png");
    ship.setTexture(texture);
    ship.setOrigin(608, 640);
    ship.setScale(0.07f, 0.07f);
}

void Ship::reset(sf::Vector2u windowSize)
{
    ship.setPosition(windowSize.x / 2.f, windowSize.y - 100.f);
}

void Ship::move(float dt, int direction, sf::Vector2u windowSize)
{
    ship.move(direction * speed * dt, 0.f);

    if (direction == 1)
        ship.setScale(-0.07f, 0.07f);

    if (direction == -1)
        ship.setScale(0.07f, 0.07f);

    float halfWidth = ship.getGlobalBounds().width / 2.f;

    if (ship.getPosition().x < halfWidth)
        ship.setPosition(halfWidth, ship.getPosition().y);

    if (ship.getPosition().x > windowSize.x - halfWidth)
        ship.setPosition(windowSize.x - halfWidth, ship.getPosition().y);
}

void Ship::draw(sf::RenderTarget &target) const
{
    target.draw(ship);
}

sf::FloatRect Ship::getBounds() const
{
    return ship.getGlobalBounds();
}
