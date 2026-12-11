#pragma once
#include <vector>
#include <SFML/Graphics.hpp>

struct MapObject
{
    sf::Vector2f position;
    float radius;
    bool isBush;
};

void initializeBattlefield();

void drawBattlefield(sf::RenderWindow& window);

void drawBushesForeground(sf::RenderWindow& window);

bool canMoveTank(
    sf::Vector2f position,
    sf::Vector2f tankSize
);

bool isInBush(sf::Vector2f position);

// Пустынное поле — второй раунд
void initializeDesertBattlefield();
void drawDesertBattlefield(sf::RenderWindow& window);
void drawDesertForeground(sf::RenderWindow& window);