#include "Game.h"
#include "Menu.h"
#include "SaveSystem.h"

#include <algorithm>
#include <iostream>

void Game::processEvents()
{
    while (const std::optional<sf::Event> event = window.pollEvent())
    {
        if (event->is<sf::Event::Closed>())
        {
            window.close();
        }

        if (const auto *keyPressed =
                event->getIf<sf::Event::KeyPressed>())
        {

            const auto key = keyPressed->code;

            // Сохранение игры - F5
            if (key == sf::Keyboard::Key::F5)
            {
                if (gameState == GameState::Playing)
                {
                    saveCurrentGame();
                }

                continue;
            }

            // Загрузка игры - F9
            if (key == sf::Keyboard::Key::F9)
            {
                if (gameState == GameState::MainMenu ||
                    gameState == GameState::Playing)
                {
                    if (loadSavedGame())
                    {
                        std::cout << " Загрузка выполнена!" << std::endl;
                    }
                    else
                    {
                        std::cout << " Сохранение не найдено!" << std::endl;
                    }
                }

                continue;
            }

            // =====================================
            // GAME OVER
            // =====================================

            if (gameState == GameState::GameOver)
            {
                if (key == sf::Keyboard::Key::Enter)
                {
                    // Повторяем раунд, на котором проиграли
                    startRoundIntro(false);
                }
                else if (key == sf::Keyboard::Key::Escape)
                {
                    gameState = GameState::MainMenu;
                }

                continue;
            }

            // =====================================
            // WINNER
            // =====================================

            if (gameState == GameState::Winner)
            {
                if (key == sf::Keyboard::Key::Enter)
                {
                    // После завершения игры начинаем заново
                    maxUnlockedRound = 1;
                    SaveSystem::resetProgress();

                    startRoundIntro(true);
                }
                else if (key == sf::Keyboard::Key::Escape)
                {
                    gameState = GameState::MainMenu;
                }

                continue;
            }

            // =====================================
            // ESCAPE
            // =====================================

            if (key == sf::Keyboard::Key::Escape)
            {
                if (gameState == GameState::Settings ||
                    gameState == GameState::Playing)
                {
                    gameState = GameState::MainMenu;
                }
                else
                {
                    window.close();
                }
            }

            // Начальный экран
            else if (gameState == GameState::TitleScreen)
            {
                gameState = GameState::MainMenu;
            }

            // Главное меню
            else if (gameState == GameState::MainMenu)
            {
                if (key == sf::Keyboard::Key::Up)
                {
                    selectedButton--;

                    if (selectedButton < 0)
                        selectedButton = 4;
                }
                else if (key == sf::Keyboard::Key::Down)
                {
                    selectedButton++;

                    if (selectedButton > 4)
                        selectedButton = 0;
                }
                else if (key == sf::Keyboard::Key::Enter)
                {
                    // CONTINUE
                    if (selectedButton == 0)
                    {
                        if (!loadSavedGame())
                        {
                            std::cout << "Сохранение не найдено!" << std::endl;
                        }
                    }

                    // NEW GAME
                    else if (selectedButton == 1)
                    {
                        // Сбрасываем открытые раунды
                        maxUnlockedRound = 1;

                        SaveSystem::resetProgress();
                        SaveSystem::deleteSave();

                        // Начинаем новую игру
                        startRoundIntro(true);
                    }

                    // SETTINGS
                    else if (selectedButton == 2)
                    {
                        gameState = GameState::Settings;
                    }

                    // EXIT
                    else if (selectedButton == 3)
                    {
                        window.close();
                    }
                }
            }

            // Настройки
            else if (gameState == GameState::Settings)
            {
                if (key == sf::Keyboard::Key::Left)
                {
                    musicVolume = std::max(
                        0.f,
                        musicVolume - 5.f);

                    music.setVolume(musicVolume);
                }
                else if (key == sf::Keyboard::Key::Right)
                {
                    musicVolume = std::min(
                        100.f,
                        musicVolume + 5.f);

                    music.setVolume(musicVolume);
                }
                else if (key == sf::Keyboard::Key::Enter)
                {
                    gameState = GameState::MainMenu;
                }
            }
        }

        // Нажатие мыши
        if (const auto *mousePressed =
                event->getIf<sf::Event::MouseButtonPressed>())
        {

            if (mousePressed->button == sf::Mouse::Button::Left)
            {
                sf::Vector2i currentPixel =
                    sf::Mouse::getPosition(window);

                sf::Vector2f currentMousePosition =
                    window.mapPixelToCoords(currentPixel);

                // Начальный экран
                if (gameState == GameState::TitleScreen)
                {
                    gameState = GameState::MainMenu;
                }

                // Главное меню
                else if (gameState == GameState::MainMenu)
                {

                    // CONTINUE
                    if (mouseOverText(
                            continueButton,
                            currentMousePosition))
                    {
                        if (!loadSavedGame())
                        {
                            std::cout << "Сохранение не найдено!" << std::endl;
                        }
                    }

                    // NEW GAME
                    else if (mouseOverText(
                                 newGameButton,
                                 currentMousePosition))
                    {
                        // Сбрасываем открытые раунды
                        maxUnlockedRound = 1;

                        SaveSystem::resetProgress();
                        SaveSystem::deleteSave();

                        // Начинаем новую игру
                        startRoundIntro(true);
                    }

                    // SETTINGS
                    else if (mouseOverText(
                                 settingsButton,
                                 currentMousePosition))
                    {
                        gameState = GameState::Settings;
                    }

                    // EXIT
                    else if (mouseOverText(
                                 exitButton,
                                 currentMousePosition))
                    {
                        window.close();
                    }
                }

                // Настройки
                else if (gameState == GameState::Settings)
                {
                    if (mouseOverText(
                            backButton,
                            currentMousePosition))
                    {
                        gameState = GameState::MainMenu;
                    }
                }
            }
        }
    }
}