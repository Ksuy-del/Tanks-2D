#pragma once

#include <SFML/System/Vector2.hpp>

#include <vector>

// Данные одного вражеского танка
struct SaveEnemyTank
{
    sf::Vector2f position;

    float angle = 0.f;
    float speed = 65.f;
    float fireTimer = 0.f;

    int health = 1;
};

// Данные снаряда
struct SaveShot
{
    sf::Vector2f position;
    sf::Vector2f velocity;
};

// Тип выпавшего предмета
enum class SaveDropType
{
    ExtraLife,
    Ammo
};

// Данные выпавшего предмета
struct SaveDrop
{
    sf::Vector2f position;
    SaveDropType type = SaveDropType::Ammo;
    float animationTime = 0.f;
};

// Полное сохранение раунда
struct SaveData
{
    // Игрок
    float playerX = 850.f;
    float playerY = 485.f;

    float playerTurretAngle = 0.f;
    float playerBodyAngle = 0.f;
    float trackAnimation = 0.f;

    int playerLives = 3;
    int playerAmmo = 20;
    int playerScore = 0;

    // Раунд
    int currentRound = 1;

    float roundTime = 180.f;

    int enemiesSpawned = 0;
    int enemiesDestroyed = 0;

    float enemySpawnTimer = 0.f;
    float nextEnemySpawnTime = 3.f;

    bool nextSpawnIsGroup = false;

    // Противники
    std::vector<SaveEnemyTank> enemies;

    // Снаряды
    std::vector<SaveShot> playerShots;
    std::vector<SaveShot> enemyShots;

    // Предметы
    std::vector<SaveDrop> drops;
};

class SaveSystem
{
public:
    static bool saveGame(const SaveData &data);
    static bool loadGame(SaveData &data);

    static bool saveExists();
    static void deleteSave();

    // Работа с прогрессом открытых раундов
    static bool saveProgress(int maxUnlockedRound);
    static bool loadProgress(int &maxUnlockedRound);
    static void resetProgress();
};