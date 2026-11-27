#include "Explosion.h"
#include <cmath>
#include <cstdint>

const float PI = 3.14159265f;

void drawExplosion(
    sf::RenderWindow &window,
    float x,
    float y,
    float progress)
{
    float radius = 20.f + progress * 100.f;

    // Огонь
    sf::CircleShape fire(radius);

    fire.setOrigin({radius,radius});
    fire.setPosition({x, y});

    fire.setFillColor(sf::Color(255, 100, 0, 200));

    window.draw(fire);

    // Внутреннее ядро
    float innerRadius = radius * 0.5f;

    sf::CircleShape core(innerRadius);

    core.setOrigin({innerRadius, innerRadius});
    core.setPosition({x, y});

    core.setFillColor(sf::Color(255, 220, 50, 220));

    window.draw(core);

    // Искры
   for (int i = 0; i < 12; i++)
    {
        const float angle =
            static_cast<float>(i) * (2.f * PI / 12.f);

        const float distance =
            progress * (60.f + static_cast<float>(i % 3) * 25.f);

        sf::CircleShape spark(5.f);

        spark.setOrigin({2.5f, 2.5f});

        spark.setPosition({
            x + std::cos(angle) * distance,
            y + std::sin(angle) * distance
        });

        spark.setFillColor(sf::Color(
            255, 170, 40,
            static_cast<std::uint8_t>(255.f * (1.f - progress))
        ));

        window.draw(spark);
    }

    // Дым
    for (int i = 0; i < 5; i++)
    {
        float smokeRadius = 15.f + progress * 15.f;

        sf::CircleShape smoke(smokeRadius);

        smoke.setPosition({
            x - 50.f + i * 25.f,
            y - 60.f - std::sin(progress + i) * 20.f
        });

        smoke.setFillColor(sf::Color(80, 80, 80, 130));

        window.draw(smoke);
    }
}