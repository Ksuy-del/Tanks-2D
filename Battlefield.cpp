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

void drawDesertBattlefield(sf::RenderWindow& window)
{
    // Основной песок
    sf::RectangleShape sand({1920.f, 1080.f});
    sand.setFillColor(sf::Color(194, 151, 87));
    window.draw(sand);

    // Дальние песчаные дюны
    for (int i = 0; i < 5; ++i)
    {
        sf::CircleShape dune(260.f);
        dune.setScale({2.0f, 0.45f});
        dune.setPosition({
            static_cast<float>(i * 480 - 200),
            static_cast<float>(i % 2 == 0 ? 80 : 230)
        });
        dune.setFillColor(sf::Color(211, 169, 102));
        window.draw(dune);
    }

    // Песчаные пятна
    for (int i = 0; i < 35; ++i)
    {
        sf::CircleShape spot(18.f + static_cast<float>(i % 5) * 5.f);
        spot.setScale({1.8f, 0.45f});
        spot.setPosition({
            static_cast<float>((i * 173) % 1850),
            static_cast<float>((i * 97) % 1000)
        });
        spot.setFillColor(sf::Color(177, 132, 72, 100));
        window.draw(spot);
    }

    // Камни
    for (int i = 0; i < 18; ++i)
    {
        sf::CircleShape rock(12.f + static_cast<float>(i % 4) * 4.f);
        rock.setPosition({
            static_cast<float>((i * 251) % 1850),
            static_cast<float>((i * 137) % 1000)
        });
        rock.setFillColor(sf::Color(105, 83, 61));
        window.draw(rock);
    }
}

void initializeDesertBattlefield()
{
    // Пока отдельная инициализация не требуется:
    // декорации пустыни создаются при отрисовке.
}

void drawDesertForeground(sf::RenderWindow& window)
{
    // Кактусы
    for (int i = 0; i < 9; ++i)
    {
        float x = static_cast<float>((i * 211 + 120) % 1800);
        float y = static_cast<float>((i * 137 + 400) % 900);

        // Основной ствол
        sf::RectangleShape cactus({14.f, 48.f});
        cactus.setOrigin({7.f, 48.f});
        cactus.setPosition({x, y});
        cactus.setFillColor(sf::Color(48, 105, 55));
        window.draw(cactus);

        // Левая ветка
        sf::RectangleShape leftBranch({10.f, 22.f});
        leftBranch.setOrigin({5.f, 22.f});
        leftBranch.setPosition({x - 10.f, y - 15.f});
        leftBranch.setFillColor(sf::Color(48, 105, 55));
        window.draw(leftBranch);

        // Правая ветка
        sf::RectangleShape rightBranch({10.f, 22.f});
        rightBranch.setOrigin({5.f, 22.f});
        rightBranch.setPosition({x + 12.f, y - 25.f});
        rightBranch.setFillColor(sf::Color(48, 105, 55));
        window.draw(rightBranch);
    }
}