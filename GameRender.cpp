#include "Game.h"
#include "Config.h"
#include "Menu.h"
#include "Tank.h"
#include "Battlefield.h"
#include "Explosion.h"

#include <iomanip>
#include <sstream>
#include <SFML/Graphics.hpp>
#include <cmath>
#include <cstdint>
#include <string>

// Главная функция отрисовки
void Game::render()
{
    window.clear(sf::Color(25, 30, 25));

    // Сбрасываем камеру перед отрисовкой любого экрана
    window.setView(window.getDefaultView());

    switch (gameState)
    {
    case GameState::TitleScreen:
        renderTitleScreen();
        break;

    case GameState::MainMenu:
        renderMenu();
        break;

    case GameState::Settings:
        renderSettings();
        break;

    case GameState::RoundSelect:
        renderRoundSelect();
        break;

    case GameState::RoundIntro:
        renderRoundIntro();
        break;

    case GameState::Playing:
        renderPlaying();
        break;

    case GameState::GameOver:
        renderGameOver();
        break;

    case GameState::Winner:
        renderWinner();
        break;
    }
}

// --------------------------------------------------
// ЗАСТАВКА
// --------------------------------------------------

void Game::renderTitleScreen()
{
    window.setView(window.getDefaultView());
    renderTankBackground();

    float titleOffsetY = std::sin(totalTime * 1.5f) * 8.f;

    sf::Color titleColor(220, 235, 140);
    sf::Color shadowColor(45, 60, 25);

    draw3DText(
        window,
        title,
        WIDTH / 2.f,
        150.f + titleOffsetY,
        titleColor,
        shadowColor);

    centerText(subtitle, WIDTH / 2.f, 250.f);
    window.draw(subtitle);

    float alpha =
        100.f + 155.f * std::abs(std::sin(totalTime * 2.5f));

    prompt.setFillColor(
        sf::Color(
            255,
            255,
            255,
            static_cast<std::uint8_t>(alpha)));

    draw3DText(
        window,
        prompt,
        WIDTH / 2.f,
        900.f,
        sf::Color::White,
        sf::Color(40, 45, 35));
}

// --------------------------------------------------
// ГЛАВНОЕ МЕНЮ
// --------------------------------------------------

void Game::renderMenu()
{
    window.setView(window.getDefaultView());

    // Фон
    renderTankBackground();

    // Название игры
    title.setFillColor(sf::Color::White);
    centerText(title, WIDTH / 2.f, 150.f);
    window.draw(title);

    // Пять пунктов меню
    sf::Text *buttons[] = {
        &continueButton,
        &newGameButton,
        &roundSelectButton,
        &settingsButton,
        &exitButton};

    for (int i = 0; i < 5; i++)
    {
        float buttonY = 310.f + i * 85.f;

        centerText(*buttons[i], WIDTH / 2.f, buttonY);

        if (i == selectedButton)
        {
            draw3DText(
                window,
                *buttons[i],
                WIDTH / 2.f,
                buttonY,
                sf::Color(255, 215, 80),
                sf::Color(70, 45, 10));
        }
        else
        {
            draw3DText(
                window,
                *buttons[i],
                WIDTH / 2.f,
                buttonY,
                sf::Color::White,
                sf::Color(45, 45, 45));
        }
    }
}

// --------------------------------------------------
// НАСТРОЙКИ
// --------------------------------------------------

void Game::renderSettings()
{
    renderTankBackground();

    draw3DText(
        window,
        settingsTitle,
        WIDTH / 2.f,
        200.f,
        sf::Color(220, 235, 140),
        sf::Color(45, 60, 25));

    volumeText.setString(
        "MUSIC VOLUME: " +
        std::to_string(static_cast<int>(musicVolume)));

    draw3DText(
        window,
        volumeText,
        WIDTH / 2.f,
        450.f,
        sf::Color::White,
        sf::Color(45, 60, 25));

    centerText(volumeHelp, WIDTH / 2.f, 570.f);
    window.draw(volumeHelp);

    draw3DText(
        window,
        backButton,
        WIDTH / 2.f,
        750.f,
        sf::Color::White,
        sf::Color(45, 60, 25));
}

// --------------------------------------------------
// ИГРОВОЙ ЭКРАН
// --------------------------------------------------

void Game::renderPlaying()
{
    // Камера следует за танком игрока
    worldView.setCenter({WIDTH / 2.f,
                         HEIGHT / 2.f});

    window.setView(worldView);

    // Игровое поле: небо, горы, земля и камни
    if (currentRound == 2)
    {
        drawDesertBattlefield(window);
    }
    else
    {
        drawBattlefield(window);
    }
    // Вражеские танки
    renderEnemies();

    // Танки игрока
    drawTank(
        window,
        playerX,
        playerY,
        playerTurretAngle,
        playerBodyAngle,
        trackAnimation);

    // Снаряды игрока
    for (const PlayerShot &shot : playerShots)
    {
        sf::CircleShape bullet(7.f);

        bullet.setOrigin({7.f, 7.f});
        bullet.setPosition(shot.position);

        bullet.setFillColor(sf::Color(80, 220, 255));
        bullet.setOutlineThickness(2.f);
        bullet.setOutlineColor(sf::Color::White);

        window.draw(bullet);
    }

    // =====================================
    // СНАРЯДЫ ПРОТИВНИКОВ
    // =====================================

    for (const EnemyShot &shot : enemyShots)
    {
        sf::CircleShape bullet(6.f);

        bullet.setOrigin({6.f, 6.f});
        bullet.setPosition(shot.position);

        bullet.setFillColor(sf::Color(255, 90, 40));
        bullet.setOutlineThickness(2.f);
        bullet.setOutlineColor(sf::Color(120, 30, 10));

        window.draw(bullet);
    }

    // Подбор дропа с вражеских танков
    renderDrops();

    // Кусты переднего плана
    if (currentRound == 2)
    {
        drawDesertForeground(window);
    }
    else
    {
        drawBushesForeground(window);
    }

    // Перекати-поле второго раунда
    if (currentRound == 2)
    {
        renderTumbleweed();
    }

    // Возвращаем обычную камеру
    window.setView(window.getDefaultView());

    // Интерфейс игрока
    renderHUD();
}

// Фон и анимация танков
void Game::renderTankBackground()
{
    drawBattlefield(window);

    // Первый танк
    drawTank(
        window,
        tank1X,
        tank1Y,
        tank1TurretAngle,
        0.f,
        0.f);

    // Второй танк
    drawTank(
        window,
        tank2X,
        tank2Y,
        tank2TurretAngle,
        0.f,
        0.f);

    // Рисуем энергетические снаряды
    for (const EnergyBolt &bolt : projectiles)
    {
        sf::CircleShape projectile(9.f);

        projectile.setOrigin({9.f, 9.f});
        projectile.setPosition(bolt.position);

        projectile.setFillColor(sf::Color(80, 220, 255));
        projectile.setOutlineThickness(3.f);
        projectile.setOutlineColor(sf::Color(180, 245, 255));

        window.draw(projectile);
    }

    // Рисуем взрыв
    if (tankScene == TankScene::Explosion)
    {
        drawExplosion(
            window,
            explosionX,
            explosionY,
            explosionTime / EXPLOSION_DURATION);
    }
}

void Game::renderHUD()
{
    // Фон панели
    sf::RectangleShape panel(
        sf::Vector2f(static_cast<float>(WIDTH), 75.f));
    panel.setPosition({0.f, 0.f});
    panel.setFillColor(sf::Color(20, 30, 25, 230));

    window.draw(panel);

    // Жизни
    livesText.setString(
        "LIVES:" + std::to_string(playerLives));
    livesText.setPosition({40.f, 20.f});

    // Боеприпасы
    ammoText.setString(
        "SCORE:" + std::to_string(playerScore));
    ammoText.setPosition({450.f, 20.f});

    // Очки
    scoreText.setString(
        "AMMO:" + std::to_string(playerAmmo));
    scoreText.setPosition({900.f, 20.f});

    // Время

    int secondsLeft = static_cast<int>(std::ceil(roundTime));

    int minutes = secondsLeft / 60;
    int seconds = secondsLeft % 60;

    std::ostringstream timeStream;
    timeStream << std::setfill('0')
               << std::setw(2) << minutes
               << ":"
               << std::setw(2) << seconds;

    timerText.setString(timeStream.str());
    timerText.setPosition({1400.f, 20.f});

    window.draw(livesText);
    window.draw(ammoText);
    window.draw(scoreText);
    window.draw(timerText);
}

void Game::renderRoundIntro()
{
    // Тёмный фон
    window.clear(sf::Color(15, 25, 20));

    // Название игры
    roundText.setString("TANKS 2D");
    roundText.setCharacterSize(75);
    roundText.setFillColor(sf::Color(230, 220, 180));
    roundText.setPosition({WIDTH / 2.f - 210.f, 250.f});

    // Надпись ROUND
    roundText.setString(
        "ROUND " + std::to_string(currentRound));
    readyText.setCharacterSize(55);
    readyText.setFillColor(sf::Color::White);
    readyText.setPosition({WIDTH / 2.f - 150.f, 400.f});

    // Приготовься
    if (countdownNumber > 0)
    {
        countdownText.setString(std::to_string(countdownNumber));
    }
    else
    {
        countdownText.setString("GO!");
    }

    countdownText.setPosition({WIDTH / 2.f - 35.f, 520.f});

    countdownText.setCharacterSize(100);
    countdownText.setFillColor(sf::Color(255, 210, 80));
    countdownText.setPosition({WIDTH / 2.f - 35.f, 520.f});

    window.draw(roundText);
    window.draw(readyText);
    window.draw(countdownText);
}

// =====================================
// ОТРИСОВКА ВРАЖЕСКИХ ТАНКОВ
// =====================================

void Game::renderEnemies()
{
    for (const EnemyTank &enemy : enemyTanks)
    {
        // Рисуем противника без PNG
        drawEnemyTank(
            window,
            enemy.position.x,
            enemy.position.y,
            enemy.angle,
            enemy.angle + 90.f,
            0.f,
            currentRound == 2);
    }
}

// ====================================
// ДРОП БОЕПРИПАСОВ И ЖИЗНЕЙ
// ====================================
void Game::renderDrops()
{

    for (const DropItem &drop : drops)
    {
        float time = drop.animationTime;

        // Плавное движение вверх-вниз
        float bob = std::sin(time * 3.f) * 6.f;

        // Небольшой поворот
        float rotation = std::sin(time * 2.f) * 8.f;

        // Положение предмета
        sf::Vector2f position(
            drop.position.x,
            drop.position.y + bob);

        // =====================================
        // ТЕНЬ ПОД ПРЕДМЕТОМ
        // =====================================

        sf::CircleShape shadow(18.f);
        shadow.setOrigin({18.f, 18.f});
        shadow.setPosition(drop.position);
        shadow.setScale({1.3f, 0.55f});
        shadow.setFillColor(sf::Color(0, 0, 0, 90));

        window.draw(shadow);

        // =====================================
        // АПТЕЧКА
        // =====================================

        if (drop.type == DropType::ExtraLife)
        {
            // Основной корпус
            sf::RectangleShape box({38.f, 30.f});

            box.setOrigin({19.f, 15.f});
            box.setPosition(position);
            box.setRotation(sf::degrees(rotation));

            box.setFillColor(sf::Color(190, 30, 35));
            box.setOutlineThickness(3.f);
            box.setOutlineColor(sf::Color(90, 15, 20));

            window.draw(box);

            // Верхняя светлая крышка
            sf::RectangleShape lid({34.f, 5.f});

            lid.setOrigin({17.f, 2.5f});
            lid.setPosition(sf::Vector2f(position.x, position.y - 10.f));
            lid.setRotation(sf::degrees(rotation));

            lid.setFillColor(sf::Color(240, 75, 70));

            window.draw(lid);

            // Белый крест — вертикальная часть
            sf::RectangleShape crossVertical({7.f, 22.f});

            crossVertical.setOrigin({3.5f, 11.f});
            crossVertical.setPosition(position);
            crossVertical.setRotation(sf::degrees(rotation));

            crossVertical.setFillColor(sf::Color::White);

            window.draw(crossVertical);

            // Белый крест — горизонтальная часть
            sf::RectangleShape crossHorizontal({22.f, 7.f});

            crossHorizontal.setOrigin({11.f, 3.5f});
            crossHorizontal.setPosition(position);
            crossHorizontal.setRotation(sf::degrees(rotation));

            crossHorizontal.setFillColor(sf::Color::White);

            window.draw(crossHorizontal);
        }

        // =====================================
        // ЯЩИК С БОЕПРИПАСАМИ
        // =====================================

        else if (drop.type == DropType::Ammo)
        {
            // Основной корпус
            sf::RectangleShape crate({40.f, 32.f});

            crate.setOrigin({20.f, 16.f});
            crate.setPosition(position);
            crate.setRotation(sf::degrees(rotation));

            crate.setFillColor(sf::Color(155, 110, 40));
            crate.setOutlineThickness(3.f);
            crate.setOutlineColor(sf::Color(65, 45, 20));

            window.draw(crate);

            // Верхняя крышка
            sf::RectangleShape lid({34.f, 6.f});

            lid.setOrigin({17.f, 3.f});
            lid.setPosition(sf::Vector2f(position.x, position.y - 10.f));
            lid.setRotation(sf::degrees(rotation));

            lid.setFillColor(sf::Color(210, 165, 65));

            window.draw(lid);

            // Металлическая полоса
            sf::RectangleShape stripe({6.f, 25.f});

            stripe.setOrigin({3.f, 12.5f});
            stripe.setPosition(position);
            stripe.setRotation(sf::degrees(rotation));

            stripe.setFillColor(sf::Color(75, 65, 45));

            window.draw(stripe);

            // Патроны сверху
            for (int i = -1; i <= 1; i++)
            {
                sf::RectangleShape bullet({6.f, 14.f});

                bullet.setOrigin({3.f, 7.f});

                bullet.setPosition(sf::Vector2f(
                    position.x + i * 11.f, position.y - 2.f));

                bullet.setRotation(sf::degrees(rotation));

                bullet.setFillColor(sf::Color(235, 190, 65));
                bullet.setOutlineThickness(1.f);
                bullet.setOutlineColor(sf::Color(100, 70, 20));

                window.draw(bullet);

                // Кончик патрона
                sf::CircleShape tip(3.f);

                tip.setOrigin({3.f, 3.f});

                tip.setPosition(sf::Vector2f(
                    position.x + i * 11.f,
                    position.y - 10.f));

                tip.setFillColor(sf::Color(245, 210, 100));

                window.draw(tip);
            }
        }
    }
}

// =====================================
// ЭКРАН GAME OVER
// =====================================

void Game::renderGameOver()
{
    window.setView(window.getDefaultView());

    renderTankBackground();

    // Главная надпись
    roundText.setString("GAME OVER");
    roundText.setCharacterSize(100);
    roundText.setFillColor(sf::Color(220, 60, 50));

    centerText(roundText, WIDTH / 2.f, 300.f);
    window.draw(roundText);

    // Итоговый счёт
    readyText.setString(
        "YOUR SCORE: " + std::to_string(playerScore));

    readyText.setCharacterSize(45);
    readyText.setFillColor(sf::Color::White);

    centerText(readyText, WIDTH / 2.f, 470.f);
    window.draw(readyText);

    // Подсказка
    countdownText.setString("ENTER - PLAY AGAIN");

    countdownText.setCharacterSize(35);
    countdownText.setFillColor(sf::Color(255, 210, 80));

    centerText(countdownText, WIDTH / 2.f, 650.f);
    window.draw(countdownText);
}

// =====================================
// ЭКРАН WINNER
// =====================================

void Game::renderWinner()
{
    window.setView(window.getDefaultView());

    renderTankBackground();

    // Главная надпись
    roundText.setString("YOU WIN!");
    roundText.setCharacterSize(100);
    roundText.setFillColor(sf::Color(255, 215, 70));

    centerText(roundText, WIDTH / 2.f, 300.f);
    window.draw(roundText);

    // Итоговый счёт
    readyText.setString(
        "YOUR SCORE: " + std::to_string(playerScore));

    readyText.setCharacterSize(45);
    readyText.setFillColor(sf::Color::White);

    centerText(readyText, WIDTH / 2.f, 470.f);
    window.draw(readyText);

    // Подсказка
    countdownText.setString("ENTER - PLAY AGAIN");

    countdownText.setCharacterSize(35);
    countdownText.setFillColor(sf::Color(255, 210, 80));

    centerText(countdownText, WIDTH / 2.f, 650.f);
    window.draw(countdownText);
}

// =====================================
// ОТРИСОВКА ПЕРЕКАТИ-ПОЛЯ
// =====================================

void Game::renderTumbleweed()
{
    sf::Vector2f center = tumbleweed.position;

    // Основные ветви
    for (int i = 0; i < 5; i++)
    {
        sf::CircleShape branch(25.f, 16);

        branch.setOrigin({25.f, 25.f});
        branch.setPosition(center);

        branch.setScale({0.35f, 1.f});

        branch.setRotation(
            sf::degrees(
                tumbleweed.rotation + i * 36.f));

        branch.setFillColor(sf::Color(145, 91, 43));

        window.draw(branch);
    }

    // Дополнительные ветви
    for (int i = 0; i < 4; i++)
    {
        sf::CircleShape branch(19.f, 12);

        branch.setOrigin({19.f, 19.f});
        branch.setPosition(center);

        branch.setScale({0.3f, 1.f});

        branch.setRotation(
            sf::degrees(
                -tumbleweed.rotation + i * 45.f));

        branch.setFillColor(sf::Color(174, 111, 55));

        window.draw(branch);
    }

    // Центральная часть куста
    sf::CircleShape middle(9.f);

    middle.setOrigin({9.f, 9.f});
    middle.setPosition(center);

    middle.setFillColor(sf::Color(112, 67, 34));

    window.draw(middle);
}