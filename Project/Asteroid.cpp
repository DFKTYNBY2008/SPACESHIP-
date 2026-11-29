#include "Asteroid.h"

sf::Texture Asteroids::texture;

Asteroids::Asteroids(float x, float y, float radius, float speed) : speedY(speed), random(std::random_device{}())
{
    static bool loaded = texture.loadFromFile("snowflake.png");

    if (!loaded)
    {
        throw std::runtime_error("snowflake.png not found");
    }

    asteroid.setTexture(texture);
    asteroid.setOrigin(960, 960);
    asteroid.setScale(radius * 2 / 1920, radius * 2 / 1920);
    asteroid.setPosition(x, y);
    

    std::uniform_real_distribution<float> newSpeedX (-100.f, 100.f);
    speedX = newSpeedX(random);
}

void Asteroids::update(float dt)
{
    asteroid.move(speedX * dt, speedY * dt);
}

void Asteroids::draw(sf::RenderTarget &target) const
{
    target.draw(asteroid);
}

sf::Vector2f Asteroids::getCenter() const
{
    return asteroid.getPosition();
}

float Asteroids::getRadius() const
{
    return asteroid.getGlobalBounds().width / 2;
}

bool Asteroids::isOffScreen(sf::Vector2u fieldSize) const
{
    float fieldDelAsteroid = 100.f;

    sf::Vector2f position = asteroid.getPosition();
    float radius = asteroid.getGlobalBounds().width / 2;

    return position.y - radius > fieldSize.y + fieldDelAsteroid ||
           position.x - radius > fieldSize.x + fieldDelAsteroid ||
           position.x + radius < -fieldDelAsteroid ||
           position.y + radius < -fieldDelAsteroid;
}

sf::FloatRect Asteroids::getBounds() const
{
    return asteroid.getGlobalBounds();
}
