#pragma once

#include <SFML/Graphics.hpp>

// ======================================
// ТАНК ИГРОКА
// ======================================

void drawTank(
    sf::RenderWindow& window,
    float x,
    float y,
    float turretAngle,
    float bodyAngle,
    float trackOffset
);

// ======================================
// ВРАЖЕСКИЙ ТАНК
// ======================================

void drawEnemyTank(
    sf::RenderWindow& window,
    float x,
    float y,
    float turretAngle,
    float bodyAngle,
    float trackOffset,
    bool desertRound
);