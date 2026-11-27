#include "Menu.h"

void centerText(sf::Text& text, float x, float y)
{
    sf::FloatRect bounds = text.getLocalBounds();

    text.setPosition({
        x - bounds.position.x - bounds.size.x / 2.f,
        y - bounds.position.y - bounds.size.y / 2.f
    });
}

bool mouseOverText(
    const sf::Text& text,
    sf::Vector2f mousePosition
)
{
    return text.getGlobalBounds().contains(mousePosition);
}

void draw3DText(
    sf::RenderWindow& window,
    sf::Text& text,
    float x,
    float y,
    sf::Color mainColor,
    sf::Color shadowColor
)
{
    centerText(text, x, y);

    sf::Vector2f originalPosition = text.getPosition();

    // Тень
    text.setFillColor(shadowColor);
    text.setPosition({
        originalPosition.x + 4.f,
        originalPosition.y + 4.f
    });

    window.draw(text);

    // Основной текст
    text.setFillColor(mainColor);
    text.setPosition(originalPosition);

    window.draw(text);
}
