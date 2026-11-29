#include <string>
#include <stdexcept>
#include "Game.h"
#include <sstream>
#include "Ship.h"
#include <fstream>


std::string Clock (float timer)
{
    int seconds = static_cast<int>(timer);
    int minutes = (seconds % 3600) / 60;
    seconds = seconds % 60;

    std::ostringstream oss;
    oss << (minutes < 10 ? "0" : "") << minutes << ":"
        << (seconds < 10 ? "0" : "") << seconds;

    return oss.str();
}


void Game::run()
{
    sf::Clock clock;
    while (window.isOpen())
    {
        float dt = clock.restart().asSeconds();

        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
            {
                window.close();
            }
            if (event.type == sf::Event::KeyPressed)
            {
                if (inMenu)
                {
                    if (event.key.code == sf::Keyboard::Enter)
                    {
                        inMenu = false;
                    }

                    if (event.key.code == sf::Keyboard::Escape)
                    {
                        window.close();
                    }
                }

                if (game_over && event.key.code == sf::Keyboard::Enter)
                {
                    restart();
                }
            }
            if (event.type == sf::Event::KeyPressed && !inMenu)
            {
                if (event.key.code == sf::Keyboard::Space)
                {
                    pause = !pause;
                }
            }
        }

        if (inMenu)
        {
            window.clear(sf::Color(5, 5, 5));
            window.draw(inMenuText1), window.draw(inMenuText2), window.draw(inMenuText3);
            window.display();
            continue;
        }

        if (!pause)
        {
            Timer += dt;
            score += field.getScore();
            field.update(dt);

            int direction = 0;
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left))
            {
                direction = -1;
            }
            else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right))
            {
                direction = 1;
            }
            ship.move(dt, direction, window.getSize());
      
            if (field.checkCollision(ship.getBounds()))
            {
                lives--;
                field.reset(window.getSize());
                if (lives == 0)
                {
                    game_over = true;

                    std::ofstream file("Results.txt", std::ios::app);
                    if(file.is_open())
                    {
                        file << "Score: " << score << " | Time: " << Clock(Timer) << std::endl;
                        file.close();
                    }
                    else
                    {
                        throw std::runtime_error("Failed to open Results.txt for writing");
                    }
                };
            };
        }

        
        window.clear();
        window.draw(background);
        field.draw(window);
        ship.draw(window);

        scoreText.setString("score: " + std::to_string(score));
        timeText.setString("time: " + Clock(Timer));

        if (lives > 1)
        {
            livesText.setString("lives: " + std::to_string(lives));
        }
        else 
        {
            livesText.setString("live: " + std::to_string(lives));
        }

        window.draw(scoreText);
        window.draw(timeText);
        window.draw(livesText);

        if (game_over)
        {
            pause = true;
        }
        if (pause && game_over)
        {
            overlay.setSize(sf::Vector2f(window.getSize().x, window.getSize().y));
            overlay.setFillColor(sf::Color(0, 0, 0, 255));
            end_scoreText.setString("score: " + std::to_string(score));
            end_timeText.setString("time: " + Clock(Timer));
            window.draw(overlay);
            window.draw(end_scoreText); window.draw(restartText);
            window.draw(end_timeText), window.draw(endText);  
        }
        if (pause && !game_over)
        {
            pauseText.setString("PAUSE");
            window.draw(pauseText);
        }
        window.display();
    }
    
    
}

void Game::restart()
{
    lives = 3;
    score = 0;
    Timer = 0.f;

    game_over = false;
    pause = false;

    field.reset(window.getSize());
    ship.reset(window.getSize());
}

Game::Game() : window(sf::VideoMode(1000, 1000), " ")
{
if (!font.loadFromFile("font.ttf"))
{
    throw std::runtime_error("font.ttf not found");
}

    backgroundTexture.loadFromFile("background.jpg");
    background.setTexture(backgroundTexture);
    background.setScale(1000.f / backgroundTexture.getSize().x, 1000.f / backgroundTexture.getSize().y);

    scoreText.setFont(font);
    scoreText.setCharacterSize(40);
    scoreText.setFillColor(sf::Color::White);
    scoreText.setPosition(10, 13);

    livesText.setFont(font);
    livesText.setCharacterSize(40);
    livesText.setFillColor(sf::Color::White);
    livesText.setPosition(400, 13);
    
    timeText.setFont(font);
    timeText.setCharacterSize(40);
    timeText.setFillColor(sf::Color::White);
    timeText.setPosition(780, 13);

    pauseText.setFont(font);
    pauseText.setCharacterSize(130);
    pauseText.setFillColor(sf::Color::White);
    pauseText.setPosition(300, 380);



    inMenuText1.setFont(font);
    inMenuText1.setCharacterSize(140);
    inMenuText1.setFillColor(sf::Color(0, 255, 255));
    inMenuText1.setPosition(170, 220);
    inMenuText1.setString("SPACESHIP");

    inMenuText2.setFont(font);
    inMenuText2.setCharacterSize(70);
    inMenuText2.setFillColor(sf::Color(50, 255, 50));
    inMenuText2.setPosition(100, 450);
    inMenuText2.setString("Press ENTER to start");

    inMenuText3.setFont(font);
    inMenuText3.setCharacterSize(70);
    inMenuText3.setFillColor(sf::Color(50, 255, 50));
    inMenuText3.setPosition(170, 540);
    inMenuText3.setString("Press ESC to exit");



    endText.setFont(font);
    endText.setCharacterSize(100);
    endText.setFillColor(sf::Color(255, 50, 50));
    endText.setPosition(220, 370);
    endText.setString("Game over!!!");    
    
    end_scoreText.setFont(font);
    end_scoreText.setCharacterSize(40);
    end_scoreText.setFillColor(sf::Color(50, 255, 50));
    end_scoreText.setPosition(240, 330);

    end_timeText.setFont(font);
    end_timeText.setCharacterSize(40);
    end_timeText.setFillColor(sf::Color(50, 255, 50));
    end_timeText.setPosition(570, 330);

    restartText.setFont(font);
    restartText.setCharacterSize(45);
    restartText.setFillColor(sf::Color(255, 255, 0));
    restartText.setPosition(220, 500);
    restartText.setString("Press ENTER to restart");

    field.reset(window.getSize());
    ship.reset(window.getSize());
}
