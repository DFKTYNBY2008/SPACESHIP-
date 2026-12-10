#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/Window/Event.hpp>
#include "GameField.h"
#include "Ship.h"

class Game
{
private:
    sf::RenderWindow window;
    sf::Font font;
    sf::Text scoreText;
    sf::Text timeText;
    sf::Text livesText;
    sf::Text pauseText;
    sf::Text inMenuText1;
    sf::Text inMenuText2;
    sf::Text inMenuText3;
    sf::RectangleShape overlay;
    sf::Text in_endText;
    sf::Text end_scoreText;
    sf::Text end_timeText;
    sf::Text endText;
    sf::Text restartText;
    sf::Texture backgroundTexture;
    sf::Sprite background;

    GameField field;
    Ship ship;

    bool pause = false;
    bool game_over = false;
    bool inMenu = true;
    int score = 0;
    int lives = 3;
    float Timer = 0.f;
    void restart();
    
public:
    Game();
    void run();
};