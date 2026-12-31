#include "Battlefield.h"
#include "Config.h"
#include "Game.h"
#include "SaveSystem.h"

#include <cmath>
#include <algorithm>
#include <random>

void Game::update(float deltaTime)
{

    if (gameState == GameState::RoundIntro)
    {
        updateRoundIntro(deltaTime);
        return;
    }

    // Если начался игровой раунд
    // обновляем игрока отдельно от декоративных танков
    if (gameState == GameState::Playing)
    {
        updatePlayer(deltaTime);
        return;
    }

    constexpr float PI = 3.14159265f;
    constexpr float BOLT_SPEED = 500.f;

    totalTime += deltaTime;

    // 1. Если происходит взрыв
    if (tankScene == TankScene::Explosion)
    {
        explosionTime += deltaTime;

        if (explosionTime >= EXPLOSION_DURATION)
        {
            // Возвращаем танки на поле
            tank1X = 200.f;
            tank2X = 1500.f;

            tank1Y = 385.f;
            tank2Y = 385.f;

            tank1Direction = -1.f;
            tank2Direction = 1.f;

            tank1FireTimer = 0.f;
            tank2FireTimer = 1.f;

            projectiles.clear();

            tankScene = TankScene::MovingRandom;
        }

        return;
    }

    // 2. Движение танков
    tank1X += tank1Direction * tankSpeed * deltaTime;
    tank2X += tank2Direction * tankSpeed * deltaTime;

    // Первый танк разворачивается у границ
    if (tank1X <= 0.f)
    {
        tank1X = 0.f;
        tank1Direction = 1.f;
    }
    else if (tank1X >= WIDTH - TANK_WIDTH)
    {
        tank1X = WIDTH - TANK_WIDTH;
        tank1Direction = -1.f;
    }

    // Второй танк разворачивается у границ
    if (tank2X <= 0.f)
    {
        tank2X = 0.f;
        tank2Direction = 1.f;
    }
    else if (tank2X >= WIDTH - TANK_WIDTH)
    {
        tank2X = WIDTH - TANK_WIDTH;
        tank2Direction = -1.f;
    }

    // 3. Вертикальное покачивание
    tank1Y = 485.f +
             std::sin(totalTime * verticalFrequency + tank1Phase) * verticalAmplitude;

    tank2Y = 485.f +
             std::sin(totalTime * verticalFrequency + tank2Phase) * verticalAmplitude;

    // 4. Вычисляем центры башен
    sf::Vector2f tank1Center(
        tank1X + 105.f,
        tank1Y + 25.f);

    sf::Vector2f tank2Center(
        tank2X + 105.f,
        tank2Y + 25.f);

    // 5. Поворачиваем башни друг к другу
    float dx = tank2Center.x - tank1Center.x;
    float dy = tank2Center.y - tank1Center.y;

    tank1TurretAngle = std::atan2(dy, dx) * 180.f / PI;

    tank2TurretAngle = std::atan2(-dy, -dx) * 180.f / PI;

    // 6. Первый танк выпускает энергетический снаряд
    tank1FireTimer += deltaTime;

    if (tank1FireTimer >= fireInterval)
    {
        tank1FireTimer = 0.f;

        float angle = tank1TurretAngle * PI / 180.f;

        sf::Vector2f direction(
            std::cos(angle),
            std::sin(angle));

        EnergyBolt bolt;

        bolt.position = tank1Center + direction * 45.f;
        bolt.velocity = direction * BOLT_SPEED;
        bolt.targetTank = 2;

        projectiles.push_back(bolt);
    }

    // 7. Второй танк выпускает энергетический снаряд
    tank2FireTimer += deltaTime;

    if (tank2FireTimer >= fireInterval)
    {
        tank2FireTimer = 0.f;

        float angle = tank2TurretAngle * PI / 180.f;

        sf::Vector2f direction(
            std::cos(angle),
            std::sin(angle));

        EnergyBolt bolt;

        bolt.position = tank2Center + direction * 45.f;
        bolt.velocity = direction * BOLT_SPEED;
        bolt.targetTank = 1;

        projectiles.push_back(bolt);
    }

    // 8. Двигаем снаряды и проверяем попадания
    for (std::size_t i = 0; i < projectiles.size();)
    {
        EnergyBolt &bolt = projectiles[i];

        bolt.position += bolt.velocity * deltaTime;

        // Определяем танк, в который летит снаряд
        float targetX;
        float targetY;

        if (bolt.targetTank == 1)
        {
            targetX = tank1X;
            targetY = tank1Y;
        }
        else
        {
            targetX = tank2X;
            targetY = tank2Y;
        }

        // Условная игровая область попадания
        bool hit =
            bolt.position.x >= targetX &&
            bolt.position.x <= targetX + TANK_WIDTH &&
            bolt.position.y >= targetY - 5.f &&
            bolt.position.y <= targetY + 95.f;

        if (hit)
        {
            // Создаём взрыв в месте попадания
            explosionX = targetX + TANK_WIDTH / 2.f;
            explosionY = targetY + 45.f;

            explosionTime = 0.f;
            tankScene = TankScene::Explosion;

            projectiles.clear();

            return;
        }

        // Удаляем снаряды, вышедшие за экран
        if (bolt.position.x < 0.f ||
            bolt.position.x > WIDTH ||
            bolt.position.y < 0.f ||
            bolt.position.y > HEIGHT)
        {
            projectiles.erase(projectiles.begin() + i);
        }
        else
        {
            ++i;
        }
    }
}

// Реализуем движение, прицеливание и стрельбу
void Game::updatePlayer(float deltaTime)
{
    constexpr float PI = 3.14159265f;
    // Обратный отсчёт раунда — 3 минуты
    if (roundTime > 0.f)
    {
        roundTime -= deltaTime;

        if (roundTime < 0.f)
            roundTime = 0.f;
    }

    // Обновляем перекати-поле только во втором раунде
    if (currentRound == 2)
    {
        updateTumbleweed(deltaTime);
    }

    // =====================================
    // ДВИЖЕНИЕ ТАНКА WASD
    // =====================================

    sf::Vector2f movement(0.f, 0.f);

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W))
        movement.y -= 1.f;

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S))
        movement.y += 1.f;

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A))
        movement.x -= 1.f;

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D))
        movement.x += 1.f;

    // Нормализация движения
    float length = std::sqrt(
        movement.x * movement.x +
        movement.y * movement.y);

    if (length > 0.f)
    {
        movement.x /= length;
        movement.y /= length;

        // Поворот корпуса в сторону движения
        playerBodyAngle =
            std::atan2(movement.y, movement.x) * 180.f / PI + 90.f;

        // Анимация гусениц
        trackAnimation += deltaTime * playerSpeed * 0.15f;
    }

    // Движение
    float distance = playerSpeed * deltaTime;

    playerX += movement.x * distance;
    playerY += movement.y * distance;

    // Границы игрового поля
    playerX = std::clamp(playerX, 0.f, WIDTH - 90.f);
    playerY = std::clamp(playerY, 0.f, HEIGHT - 130.f);

    // =====================================
    //  ПРИЦЕЛИВАНИЕ МЫШЬЮ
    // =====================================
    // Получаем положение мыши
    sf::Vector2i mousePixel = sf::Mouse::getPosition(window);
    sf::Vector2f mousePosition = window.mapPixelToCoords(mousePixel);

    // Центр башни танка

    sf::Vector2f turretCenter(
        playerX + 105.f,
        playerY + 25.f);

    // Вычисляем направление башни к мыши
    float dx = mousePosition.x - turretCenter.x;
    float dy = mousePosition.y - turretCenter.y;

    playerTurretAngle = std::atan2(dy, dx) * 180.f / PI;

    // =====================================
    // СТРЕЛЬБА ИЗ СТВОЛА
    // =====================================
    constexpr float SHOT_SPEED = 650.f;
    constexpr float BARREL_LENGTH = 65.f;

    playerFireTimer += deltaTime;

    if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left) &&
        playerFireTimer >= playerFireInterval &&
        playerAmmo > 0)
    {
        playerFireTimer = 0.f;

        float angle = playerTurretAngle * PI / 180.f;

        sf::Vector2f direction(
            std::cos(angle),
            std::sin(angle));

        // Центр башни танка
        sf::Vector2f turretCenter(
            playerX + 45.f,
            playerY + 65.f);

        // Начало снаряда — у самого конца ствола
        PlayerShot shot{};

        shot.position = {
            turretCenter.x + direction.x * (BARREL_LENGTH + 5.f),
            turretCenter.y + direction.y * (BARREL_LENGTH + 5.f)};

        shot.velocity = {
            direction.x * SHOT_SPEED,
            direction.y * SHOT_SPEED};

        playerShots.push_back(shot);

        playerAmmo--;
    }

    // =====================================
    // ДВИЖЕНИЕ СНАРЯДОВ И СТОЛКНОВЕНИЯ
    // =====================================
    for (std::size_t i = 0; i < playerShots.size();)
    {
        // Перемещаем снаряд
        playerShots[i].position +=
            playerShots[i].velocity * deltaTime;

        sf::Vector2f shotPosition = playerShots[i].position;

        // Проверяем выход за пределы экрана
        if (shotPosition.x < 0.f || shotPosition.x > WIDTH ||
            shotPosition.y < 0.f || shotPosition.y > HEIGHT)
        {
            playerShots.erase(playerShots.begin() + i);
            continue;
        }

        // Область снаряда
        sf::FloatRect shotBounds(
            {shotPosition.x - 7.f, shotPosition.y - 7.f},
            {14.f, 14.f});

        bool hit = false;

        // Проверяем столкновение с каждым противником
        for (std::size_t j = 0; j < enemyTanks.size();)
        {
            sf::FloatRect enemyBounds(
                enemyTanks[j].position,
                {90.f, 130.f});

            if (shotBounds.findIntersection(enemyBounds))
            {
                // Попадание!
                enemyTanks[j].health--;

                hit = true;

                // Уничтожение противника
                if (enemyTanks[j].health <= 0)
                {
                    // Запоминаем место уничтожения танка
                    sf::Vector2f dropPosition(
                        enemyTanks[j].position.x + 45.f,
                        enemyTanks[j].position.y + 65.f);

                    // Вероятность выпадения — 35%
                    std::uniform_int_distribution<int> chance(1, 100);

                    if (chance(randomGenerator) <= 35)
                    {
                        std::uniform_int_distribution<int> dropChoice(0, 1);

                        DropItem drop;
                        drop.position = dropPosition;

                        if (dropChoice(randomGenerator) == 0)
                            drop.type = DropType::ExtraLife;
                        else
                            drop.type = DropType::Ammo;

                        drops.push_back(drop);
                    }

                    enemyTanks.erase(enemyTanks.begin() + j);
                    enemiesDestroyed++;
                    playerScore += 100;
                }
            }

            ++j;
        }

        // Удаляем снаряд после попадания
        if (hit)
        {
            playerShots.erase(playerShots.begin() + i);
        }
        else
        {
            ++i;
        }
    }
    // =====================================
    // ПОДБОР ВЫПАВШИХ ПРЕДМЕТОВ
    // =====================================

    sf::Vector2f playerCenter(
        playerX + 45.f,
        playerY + 65.f);

    for (std::size_t i = 0; i < drops.size();)
    {
        drops[i].animationTime += deltaTime;

        float dx = drops[i].position.x - playerCenter.x;
        float dy = drops[i].position.y - playerCenter.y;

        float distance = std::sqrt(dx * dx + dy * dy);

        if (distance < 65.f)
        {
            if (drops[i].type == DropType::ExtraLife &&
                playerLives < 5)
            {
                playerLives++;
                drops.erase(drops.begin() + i);
                continue;
            }

            if (drops[i].type == DropType::Ammo &&
                playerAmmo < 20)
            {
                playerAmmo = std::min(playerAmmo + 5, 20);
                drops.erase(drops.begin() + i);
                continue;
            }
        }

        ++i;
    }

    // Обновляем вражеские танки
    updateEnemies(deltaTime);

    // =====================================
    // ПРОВЕРКА ОКОНЧАНИЯ РАУНДА
    // =====================================

    // 1. Игрок потерял все жизни
    if (playerLives <= 0)
    {
        playerLives = 0;
        roundActive = false;
        gameState = GameState::GameOver;
        return;
    }

    // 2. Проверяем, уничтожены ли все противники

    const int targetEnemyCount =
        ROUND_ENEMY_COUNTS[currentRound - 1];

    bool allEnemiesDefeated =
        enemiesSpawned >= targetEnemyCount &&
        enemiesDestroyed >= targetEnemyCount &&
        enemyTanks.empty();

    // 3. Все противники уничтожены
    if (allEnemiesDefeated)
    {
        roundActive = false;

        // Если завершён не последний раунд,
        // открываем следующий
        if (currentRound < TOTAL_ROUNDS)
        {
            maxUnlockedRound = std::max(
                maxUnlockedRound,
                currentRound + 1);

            // Сохраняем открытые раунды
            SaveSystem::saveProgress(maxUnlockedRound);

            // Переходим к следующему раунду
            currentRound++;

            startRoundIntro();
        }
        else
        {
            // Пройдены все пять раундов
            gameState = GameState::Winner;
        }

        return;
    }

    // 4. Время закончилось, но противники остались
    if (roundTime <= 0.f)
    {
        roundTime = 0.f;
        roundActive = false;
        gameState = GameState::GameOver;
        return;
    }
}

void Game::updateRoundIntro(float deltaTime)
{
    introTimer += deltaTime;

    // Первая секунда
    if (introTimer < 1.f)
    {
        countdownNumber = 3;
    }
    // Вторая секунда
    else if (introTimer < 2.f)
    {
        countdownNumber = 2;
    }
    // Третья секунда
    else if (introTimer < 3.f)
    {
        countdownNumber = 1;
    }
    // Показываем GO!
    else if (introTimer < 4.f)
    {
        countdownNumber = 0;
    }
    // Начинаем игру
    else
    {
        gameState = GameState::Playing;
        return;
    }
}

// =====================================
// ПОЯВЛЕНИЕ ВРАЖЕСКИХ ТАНКОВ
// =====================================
void Game::spawnEnemies()
{
    // Параметры противников для текущего раунда
    const int roundIndex = currentRound - 1;

    const int targetEnemyCount =
        ROUND_ENEMY_COUNTS[roundIndex];

    const float enemySpeed =
        ROUND_ENEMY_SPEEDS[roundIndex];

    const int enemyHealth =
        ROUND_ENEMY_HEALTH[roundIndex];

    int remaining = targetEnemyCount - enemiesSpawned;

    std::uniform_int_distribution<int> groupSize(2, 3);

    int amount = 1;

    // Чередуем одиночных и групповых противников
    if (nextSpawnIsGroup)
    {
        amount = groupSize(randomGenerator);
    }

    nextSpawnIsGroup = !nextSpawnIsGroup;

    // Не создаём больше противников, чем осталось
    amount = std::min(amount, remaining);

    for (int i = 0; i < amount; i++)
    {
        bool positionFound = false;

        std::uniform_real_distribution<float> randomX(
            50.f, static_cast<float>(WIDTH) - 140.f);

        std::uniform_real_distribution<float> randomY(
            270.f, static_cast<float>(HEIGHT) - 180.f);

        for (int attempt = 0; attempt < 100; attempt++)
        {
            sf::Vector2f position(
                randomX(randomGenerator),
                randomY(randomGenerator));

            float dx = position.x - playerX;
            float dy = position.y - playerY;

            float distance = std::sqrt(dx * dx + dy * dy);

            // Не появляемся рядом с игроком
            if (distance < 350.f)
                continue;

            // Проверяем, что место свободно от камней
            if (!canMoveTank(position, {90.f, 130.f}))
                continue;

            EnemyTank enemy;

            enemy.position = position;
            enemy.speed = enemySpeed;
            enemy.health = enemyHealth;

            enemyTanks.push_back(enemy);

            enemiesSpawned++;

            positionFound = true;
            break;
        }

        if (!positionFound)
            break;
    }
}

// =====================================
// ОБНОВЛЕНИЕ ВРАЖЕСКИХ ТАНКОВ
// =====================================
void Game::updateEnemies(float deltaTime)
{
    // Параметры противников для текущего раунда
    const int roundIndex = currentRound - 1;

    const int targetEnemyCount =
        ROUND_ENEMY_COUNTS[roundIndex];

    const float spawnMin =
        ROUND_SPAWN_MIN[roundIndex];

    const float spawnMax =
        ROUND_SPAWN_MAX[roundIndex];

    // Таймер появления
    if (enemiesSpawned < targetEnemyCount && enemyTanks.size() < 8)
    {
        enemySpawnTimer += deltaTime;

        if (enemySpawnTimer >= nextEnemySpawnTime)
        {
            enemySpawnTimer = 0.f;
            std::uniform_real_distribution<float> spawnDelay(
                spawnMin,
                spawnMax);

            nextEnemySpawnTime = spawnDelay(randomGenerator);
            spawnEnemies();
        }
    }

    constexpr float PI = 3.14159265f;
    constexpr float ENEMY_SHOT_SPEED = 350.f;

    for (EnemyTank &enemy : enemyTanks)
    {
        // Центр противника
        sf::Vector2f enemyCenter(
            enemy.position.x + 45.f,
            enemy.position.y + 65.f);

        // Центр игрока
        sf::Vector2f playerCenter(
            playerX + 45.f,
            playerY + 65.f);

        // Направление к игроку
        float dx = playerCenter.x - enemyCenter.x;
        float dy = playerCenter.y - enemyCenter.y;

        float length = std::sqrt(dx * dx + dy * dy);

        if (length > 1.f)
        {
            dx /= length;
            dy /= length;
        }

        // Поворот башни к игроку
        enemy.angle = std::atan2(dy, dx) * 180.f / PI;

        // Движение противника
        float distance = enemy.speed * deltaTime;

        sf::Vector2f nextX(
            enemy.position.x + dx * distance,
            enemy.position.y);

        if (canMoveTank(nextX, {90.f, 130.f}))
            enemy.position.x = nextX.x;

        sf::Vector2f nextY(
            enemy.position.x,
            enemy.position.y + dy * distance);

        if (canMoveTank(nextY, {90.f, 130.f}))
            enemy.position.y = nextY.y;

        // =====================================
        // СТРЕЛЬБА ПРОТИВНИКА
        // =====================================

        enemy.fireTimer += deltaTime;

        if (enemy.fireTimer >= enemyFireInterval)
        {
            enemy.fireTimer = 0.f;

            EnemyShot shot{};

            // Снаряд появляется у конца ствола
            shot.position = {
                enemyCenter.x + dx * 70.f,
                enemyCenter.y + dy * 70.f};

            shot.velocity = {
                dx * ENEMY_SHOT_SPEED,
                dy * ENEMY_SHOT_SPEED};

            enemyShots.push_back(shot);
        }
    }

    // =====================================
    // ПОПАДАНИЯ В ИГРОКА
    // =====================================

    if (playerHitCooldown > 0.f)
        playerHitCooldown -= deltaTime;

    sf::FloatRect playerBounds(
        {playerX, playerY},
        {90.f, 130.f});

    for (std::size_t i = 0; i < enemyShots.size();)
    {
        enemyShots[i].position +=
            enemyShots[i].velocity * deltaTime;

        sf::Vector2f position = enemyShots[i].position;

        // Удаляем снаряды за пределами экрана
        if (position.x < 0.f || position.x > WIDTH ||
            position.y < 0.f || position.y > HEIGHT)
        {
            enemyShots.erase(enemyShots.begin() + i);
            continue;
        }

        sf::FloatRect shotBounds(
            {position.x - 6.f, position.y - 6.f},
            {12.f, 12.f});

        if (shotBounds.findIntersection(playerBounds))
        {
            if (playerHitCooldown <= 0.f)
            {
                playerLives--;
                playerHitCooldown = 1.2f;
            }

            enemyShots.erase(enemyShots.begin() + i);
            continue;
        }

        ++i;
    }
}

// =====================================
// ОБНОВЛЕНИЕ ПЕРЕКАТИ-ПОЛЯ
// =====================================

void Game::updateTumbleweed(float deltaTime)
{
    // Время анимации
    tumbleweed.animationTime += deltaTime;

    // Движение вправо
    tumbleweed.position.x += tumbleweed.speed * deltaTime;

    // Вращение
    tumbleweed.rotation += tumbleweed.rotationSpeed * deltaTime;

    // Небольшое покачивание по вертикали
    tumbleweed.position.y =
        HEIGHT * 0.55f +
        std::sin(tumbleweed.animationTime * 1.5f) * 25.f;

    // Когда куст покидает поле,
    // возвращаем его за левую границу
    if (tumbleweed.position.x > WIDTH + 45.f)
    {
        tumbleweed.position.x = -45.f;
    }
}