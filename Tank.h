#pragma once

#include <SFML/Graphics.hpp>

void drawTank(sf::RenderWindow& window, 
    float x, 
    float y,
    float turretAngle,
    float bodyAngle = 0.f,
    float trackOffset = 0.f
);

void drawEnemyTank(
    sf::RenderWindow& window,
    float x,
    float y,
    float turretAngle,
    float bodyAngle,
    float trackOffset
);