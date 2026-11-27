#include "Battlefield.h"
#include "Config.h"
#include <algorithm>
#include <random>
#include <cmath>

// Размер игрового мира
constexpr float MAP_SIZE = 6000.f;

// Все объекты карты
static std::vector<MapObject> mapObjects;

// Генератор случайных чисел
static std::mt19937 generator(std::random_device{}());

void initializeBattlefield()
{
    mapObjects.clear();

    // Координаты объектов по всему игровому экрану
    std::uniform_real_distribution<float> coordinateX(
        60.f, static_cast<float>(WIDTH) - 60.f);

    std::uniform_real_distribution<float> coordinateY(
        60.f, static_cast<float>(HEIGHT) - 60.f);

    std::uniform_real_distribution<float> rockSize(12.f, 25.f);
    std::uniform_real_distribution<float> bushSize(25.f, 38.f);

    // Камни
    for (int i = 0; i < 35; i++)
    {
        MapObject object;

        object.position = {
            coordinateX(generator),
            coordinateY(generator)};

        object.radius = rockSize(generator);
        object.isBush = false;

        mapObjects.push_back(object);
    }

    // Кусты
    for (int i = 0; i < 12; i++)
    {
        MapObject object;

        object.position = {
            coordinateX(generator),
            coordinateY(generator)};

        object.radius = bushSize(generator);
        object.isBush = true;

        mapObjects.push_back(object);
    }
}

// Отрисовка земли и камней
void drawBattlefield(sf::RenderWindow &window)
{
    sf::Vector2u windowSize = window.getSize();

    float width = static_cast<float>(windowSize.x);
    float height = static_cast<float>(windowSize.y);

    // =================================
    // 1. ОСНОВНАЯ ПОВЕРХНОСТЬ
    // =================================

    sf::RectangleShape ground({width, height});

    ground.setPosition({0.f, 0.f});
    ground.setFillColor(sf::Color(85, 83, 55));

    window.draw(ground);

    // =================================
    // 2. ПЯТНА ЗЕМЛИ
    // =================================

    for (int i = 0; i < 45; i++)
    {
        float x = static_cast<float>((i * 173) % WIDTH);
        float y = static_cast<float>((i * 97) % HEIGHT);

        sf::CircleShape patch(25.f + (i % 4) * 8.f, 8);

        patch.setOrigin({patch.getRadius(),
                         patch.getRadius()});

        patch.setPosition({x, y});

        patch.setFillColor(sf::Color(75, 78, 48, 100));

        window.draw(patch);
    }

    // =================================
    // 3. МЕЛКАЯ РАСТИТЕЛЬНОСТЬ
    // =================================

    for (int i = 0; i < 100; i++)
    {
        float x = static_cast<float>((i * 137) % WIDTH);
        float y = static_cast<float>((i * 83) % HEIGHT);

        sf::CircleShape grass(3.f + (i % 3), 5);

        grass.setPosition({x, y});

        grass.setFillColor(sf::Color(115, 115, 65));

        window.draw(grass);
    }

    // =================================
    // 4. КАМНИ
    // =================================

    for (const MapObject &object : mapObjects)
    {
        if (object.isBush)
            continue;

        // Тень камня
        sf::CircleShape shadow(object.radius, 8);

        shadow.setOrigin({object.radius,
                          object.radius});

        shadow.setPosition({object.position.x + 5.f,
                            object.position.y + 5.f});

        shadow.setFillColor(sf::Color(30, 30, 25, 100));

        window.draw(shadow);

        // Сам камень
        sf::CircleShape rock(object.radius, 8);

        rock.setOrigin({object.radius,
                        object.radius});

        rock.setPosition(object.position);

        rock.setFillColor(sf::Color(115, 112, 103));
        rock.setOutlineThickness(3.f);
        rock.setOutlineColor(sf::Color(65, 65, 60));

        window.draw(rock);

        // Светлая часть камня
        sf::CircleShape highlight(
            object.radius * 0.35f,
            6);

        highlight.setPosition({object.position.x - object.radius * 0.35f,
                               object.position.y - object.radius * 0.4f});

        highlight.setFillColor(sf::Color(160, 155, 135, 130));

        window.draw(highlight);
    }
}
// Отрисовка переднего слоя кустов
void drawBushesForeground(sf::RenderWindow &window)
{
    for (const MapObject &object : mapObjects)
    {
        if (!object.isBush)
            continue;

        float r = object.radius;

        // Тень
        sf::CircleShape shadow(r, 12);

        shadow.setOrigin({r, r});
        shadow.setPosition({object.position.x + 5.f,
                            object.position.y + 5.f});

        shadow.setFillColor(sf::Color(20, 30, 15, 100));

        window.draw(shadow);

        // Основная часть куста
        sf::CircleShape bush(r, 12);

        bush.setOrigin({r, r});
        bush.setPosition(object.position);

        bush.setFillColor(sf::Color(30, 95, 30));
        bush.setOutlineThickness(3.f);
        bush.setOutlineColor(sf::Color(20, 60, 20));

        window.draw(bush);

        // Листва
        for (int i = 0; i < 5; i++)
        {
            float angle = i * 1.256f;

            float leafX = object.position.x +
                          std::cos(angle) * r * 0.4f;

            float leafY = object.position.y +
                          std::sin(angle) * r * 0.4f;

            sf::CircleShape leaf(r * 0.45f, 8);

            leaf.setOrigin({r * 0.45f,
                            r * 0.45f});

            leaf.setPosition({leafX, leafY});

            leaf.setFillColor(sf::Color(45, 125, 40));

            window.draw(leaf);
        }
    }
}
bool canMoveTank(
    sf::Vector2f position,
    sf::Vector2f tankSize)
{
    sf::FloatRect tankBounds(position, tankSize);

    for (const MapObject &object : mapObjects)
    {
        if (object.isBush)
            continue;

        float closestX = std::clamp(
            object.position.x,
            tankBounds.position.x,
            tankBounds.position.x + tankBounds.size.x);

        float closestY = std::clamp(
            object.position.y,
            tankBounds.position.y,
            tankBounds.position.y + tankBounds.size.y);

        float dx = object.position.x - closestX;
        float dy = object.position.y - closestY;

        if (dx * dx + dy * dy <
            object.radius * object.radius)
        {
            return false;
        }
    }

    return true;
}

// Проверка нахождения танка в кустах
bool isInBush(sf::Vector2f position)
{
    for (const MapObject &object : mapObjects)
    {
        if (!object.isBush)
            continue;

        float dx = position.x - object.position.x;
        float dy = position.y - object.position.y;

        float distance = std::sqrt(dx * dx + dy * dy);

        if (distance < object.radius)
            return true;
    }

    return false;
}