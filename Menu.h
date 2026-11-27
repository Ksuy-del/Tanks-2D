#pragma once

#include <SFML/Graphics.hpp>

bool mouseOverText(
    const sf::Text& text,
    sf::Vector2f mousePosition
);

void centerText(sf::Text& text, float x, float y);

void draw3DText(
    sf::RenderWindow& window,
    sf::Text& text,
    float x,
    float y,
    sf::Color mainColor,
    sf::Color shadowColor
);