#include "Tank.h"
#include <cmath>

// ======================================
// ТАНК ИГРОКА
// ======================================

void drawTank(
    sf::RenderWindow &window,
    float x,
    float y,
    float turretAngle,
    float bodyAngle,
    float trackOffset)
{
    // Центр танка
    sf::Vector2f center(x + 45.f, y + 65.f);

    // Поворот корпуса
    sf::RenderStates bodyStates;
    bodyStates.transform.translate(center);
    bodyStates.transform.rotate(sf::degrees(bodyAngle));

    // =====================================
    // ГУСЕНИЦЫ
    // =====================================

    sf::RectangleShape leftTrack({22.f, 130.f});
    leftTrack.setPosition({-45.f, -65.f});
    leftTrack.setFillColor(sf::Color(35, 40, 30));
    leftTrack.setOutlineThickness(2.f);
    leftTrack.setOutlineColor(sf::Color(100, 110, 80));
    window.draw(leftTrack, bodyStates);

    sf::RectangleShape rightTrack({22.f, 130.f});
    rightTrack.setPosition({23.f, -65.f});
    rightTrack.setFillColor(sf::Color(35, 40, 30));
    rightTrack.setOutlineThickness(2.f);
    rightTrack.setOutlineColor(sf::Color(100, 110, 80));
    window.draw(rightTrack, bodyStates);

    // =====================================
    // ДВИЖУЩИЕСЯ СЕГМЕНТЫ ГУСЕНИЦ
    // =====================================

    float offset = std::fmod(trackOffset, 18.f);

    for (int i = 0; i < 9; i++)
    {
        float treadY = -65.f + i * 18.f + offset;

        if (treadY > 65.f)
            treadY -= 162.f;

        sf::RectangleShape leftTread({18.f, 5.f});
        leftTread.setPosition({-43.f, treadY});
        leftTread.setFillColor(sf::Color(115, 120, 90));
        window.draw(leftTread, bodyStates);

        sf::RectangleShape rightTread({18.f, 5.f});
        rightTread.setPosition({25.f, treadY});
        rightTread.setFillColor(sf::Color(115, 120, 90));
        window.draw(rightTread, bodyStates);
    }

    // =====================================
    // КОРПУС
    // =====================================

    sf::RectangleShape body({65.f, 105.f});
    body.setOrigin({32.5f, 52.5f});
    body.setPosition({0.f, 0.f});

    // Цвет игрока всегда зелёный
    body.setFillColor(sf::Color(45, 125, 45));
    body.setOutlineThickness(3.f);
    body.setOutlineColor(sf::Color(20, 65, 25));

    window.draw(body, bodyStates);

    // =====================================
    // БАШНЯ И СТВОЛ
    // =====================================

    sf::RenderStates turretStates;
    turretStates.transform.translate(center);
    turretStates.transform.rotate(sf::degrees(turretAngle));

    sf::RectangleShape barrel({65.f, 12.f});
    barrel.setOrigin({0.f, 6.f});
    barrel.setPosition({0.f, 0.f});
    barrel.setFillColor(sf::Color(65, 145, 55));
    barrel.setOutlineThickness(2.f);
    barrel.setOutlineColor(sf::Color(25, 75, 25));

    window.draw(barrel, turretStates);

    sf::CircleShape turret(24.f);
    turret.setOrigin({24.f, 24.f});
    turret.setPosition({0.f, 0.f});
    turret.setFillColor(sf::Color(65, 155, 55));
    turret.setOutlineThickness(3.f);
    turret.setOutlineColor(sf::Color(25, 85, 30));

    window.draw(turret, turretStates);

    sf::CircleShape hatch(9.f);
    hatch.setOrigin({9.f, 9.f});
    hatch.setPosition({0.f, 0.f});
    hatch.setFillColor(sf::Color(35, 95, 35));

    window.draw(hatch, turretStates);
}

// ======================================
// ВРАЖЕСКИЙ ТАНК
// ======================================

void drawEnemyTank(
    sf::RenderWindow &window,
    float x,
    float y,
    float turretAngle,
    float bodyAngle,
    float trackOffset,
    bool desertRound)
{
    sf::Vector2f center(x + 45.f, y + 65.f);

    sf::RenderStates bodyStates;
    bodyStates.transform.translate(center);
    bodyStates.transform.rotate(sf::degrees(bodyAngle));

    // =====================================
    // ГУСЕНИЦЫ
    // =====================================

    sf::RectangleShape leftTrack({22.f, 130.f});
    leftTrack.setPosition({-45.f, -65.f});
    leftTrack.setFillColor(sf::Color(30, 35, 25));
    leftTrack.setOutlineThickness(2.f);
    leftTrack.setOutlineColor(sf::Color(80, 90, 55));
    window.draw(leftTrack, bodyStates);

    sf::RectangleShape rightTrack({22.f, 130.f});
    rightTrack.setPosition({23.f, -65.f});
    rightTrack.setFillColor(sf::Color(30, 35, 25));
    rightTrack.setOutlineThickness(2.f);
    rightTrack.setOutlineColor(sf::Color(80, 90, 55));
    window.draw(rightTrack, bodyStates);

    // =====================================
    // СЕГМЕНТЫ ГУСЕНИЦ
    // =====================================

    float offset = std::fmod(trackOffset, 18.f);

    for (int i = 0; i < 9; i++)
    {
        float treadY = -65.f + i * 18.f + offset;

        if (treadY > 65.f)
            treadY -= 162.f;

        sf::RectangleShape leftTread({18.f, 5.f});
        leftTread.setPosition({-43.f, treadY});
        leftTread.setFillColor(sf::Color(110, 115, 75));
        window.draw(leftTread, bodyStates);

        sf::RectangleShape rightTread({18.f, 5.f});
        rightTread.setPosition({25.f, treadY});
        rightTread.setFillColor(sf::Color(110, 115, 75));
        window.draw(rightTread, bodyStates);
    }

    // =====================================
    // КОРПУС
    // =====================================

    sf::RectangleShape body({65.f, 105.f});
    body.setOrigin({32.5f, 52.5f});
    body.setPosition({0.f, 0.f});

    body.setFillColor(
        desertRound
            ? sf::Color(190, 150, 45)
            : sf::Color(45, 125, 45));

    body.setOutlineThickness(3.f);

    body.setOutlineColor(
        desertRound
            ? sf::Color(105, 75, 20)
            : sf::Color(20, 65, 25));

    window.draw(body, bodyStates);

    // =====================================
    // БАШНЯ И СТВОЛ
    // =====================================

    sf::RenderStates turretStates;
    turretStates.transform.translate(center);
    turretStates.transform.rotate(sf::degrees(turretAngle));

    sf::RectangleShape barrel({65.f, 12.f});
    barrel.setOrigin({0.f, 6.f});
    barrel.setPosition({0.f, 0.f});

    barrel.setFillColor(
        desertRound
            ? sf::Color(210, 175, 65)
            : sf::Color(65, 145, 55));

    barrel.setOutlineThickness(2.f);

    barrel.setOutlineColor(
        desertRound
            ? sf::Color(100, 75, 25)
            : sf::Color(25, 75, 25));

    window.draw(barrel, turretStates);

    sf::CircleShape turret(24.f);
    turret.setOrigin({24.f, 24.f});
    turret.setPosition({0.f, 0.f});

    turret.setFillColor(
        desertRound
            ? sf::Color(225, 185, 55)
            : sf::Color(65, 155, 55));

    turret.setOutlineThickness(3.f);

    turret.setOutlineColor(
        desertRound
            ? sf::Color(120, 85, 25)
            : sf::Color(25, 85, 30));

    window.draw(turret, turretStates);

    sf::CircleShape hatch(9.f);
    hatch.setOrigin({9.f, 9.f});
    hatch.setPosition({0.f, 0.f});

    hatch.setFillColor(
        desertRound
            ? sf::Color(150, 110, 30)
            : sf::Color(35, 95, 35));

    window.draw(hatch, turretStates);
}