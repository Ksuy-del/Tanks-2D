#include "SaveSystem.h"

#include <fstream>
#include <cstdio>
#include <cstddef>
#include <limits>

namespace
{
    const char *SAVE_FILE = "savegame.txt";
    const char* PROGRESS_FILE = "progress.txt";

    constexpr int SAVE_VERSION = 2;
    constexpr std::size_t MAX_OBJECTS = 10000;
}

// =====================================
// СОХРАНЕНИЕ ИГРЫ
// =====================================

bool SaveSystem::saveGame(const SaveData &data)
{
    std::ofstream file(SAVE_FILE);

    if (!file.is_open())
        return false;

    file.precision(std::numeric_limits<float>::max_digits10);

    // Версия файла
    file << SAVE_VERSION << '\n';

    // Игрок
    file << data.playerX << '\n';
    file << data.playerY << '\n';

    file << data.playerTurretAngle << '\n';
    file << data.playerBodyAngle << '\n';
    file << data.trackAnimation << '\n';

    file << data.playerLives << '\n';
    file << data.playerAmmo << '\n';
    file << data.playerScore << '\n';

    // Раунд
    file << data.currentRound << '\n';
    file << data.roundTime << '\n';

    file << data.enemiesSpawned << '\n';
    file << data.enemiesDestroyed << '\n';

    file << data.enemySpawnTimer << '\n';
    file << data.nextEnemySpawnTime << '\n';

    file << data.nextSpawnIsGroup << '\n';

    // Вражеские танки
    file << data.enemies.size() << '\n';

    for (const SaveEnemyTank &enemy : data.enemies)
    {
        file << enemy.position.x << ' '
             << enemy.position.y << ' '
             << enemy.angle << ' '
             << enemy.speed << ' '
             << enemy.fireTimer << ' '
             << enemy.health << '\n';
    }

    // Снаряды игрока
    file << data.playerShots.size() << '\n';

    for (const SaveShot &shot : data.playerShots)
    {
        file << shot.position.x << ' '
             << shot.position.y << ' '
             << shot.velocity.x << ' '
             << shot.velocity.y << '\n';
    }

    // Снаряды противников
    file << data.enemyShots.size() << '\n';

    for (const SaveShot &shot : data.enemyShots)
    {
        file << shot.position.x << ' '
             << shot.position.y << ' '
             << shot.velocity.x << ' '
             << shot.velocity.y << '\n';
    }

    // Выпавшие предметы
    file << data.drops.size() << '\n';

    for (const SaveDrop &drop : data.drops)
    {
        file << drop.position.x << ' '
             << drop.position.y << ' '
             << static_cast<int>(drop.type) << ' '
             << drop.animationTime << '\n';
    }

    return file.good();
}

// =====================================
// ЗАГРУЗКА ИГРЫ
// =====================================

bool SaveSystem::loadGame(SaveData &data)
{
    std::ifstream file(SAVE_FILE);

    if (!file.is_open())
        return false;

    SaveData loadedData;

    int version = 0;

    if (!(file >> version))
        return false;

    if (version != SAVE_VERSION)
        return false;

    // Игрок
    if (!(file >> loadedData.playerX >> loadedData.playerY >> loadedData.playerTurretAngle >> loadedData.playerBodyAngle >> loadedData.trackAnimation >> loadedData.playerLives >> loadedData.playerAmmo >> loadedData.playerScore))
    {
        return false;
    }

    // Раунд
    if (!(file >> loadedData.currentRound >> loadedData.roundTime >> loadedData.enemiesSpawned >> loadedData.enemiesDestroyed >> loadedData.enemySpawnTimer >> loadedData.nextEnemySpawnTime >> loadedData.nextSpawnIsGroup))
    {
        return false;
    }

    // Проверка основных значений
    if (loadedData.currentRound < 1 ||
        loadedData.currentRound > 5 ||
        loadedData.playerLives < 1 ||
        loadedData.playerLives > 5 ||
        loadedData.playerAmmo < 0 ||
        loadedData.playerAmmo > 20 ||
        loadedData.playerScore < 0 ||
        loadedData.roundTime < 0.f ||
        loadedData.roundTime > 180.f)
    {
        return false;
    }

    std::size_t count = 0;

    // Вражеские танки
    if (!(file >> count) || count > MAX_OBJECTS)
        return false;
    loadedData.enemies.resize(count);

    for (SaveEnemyTank &enemy : loadedData.enemies)
    {
        if (!(file >> enemy.position.x >> enemy.position.y >> enemy.angle >> enemy.speed >> enemy.fireTimer >> enemy.health))
        {
            return false;
        }
    }

    // Снаряды игрока
    if (!(file >> count) || count > MAX_OBJECTS)
        return false;

    loadedData.playerShots.resize(count);

    for (SaveShot &shot : loadedData.playerShots)
    {
        if (!(file >> shot.position.x >> shot.position.y >> shot.velocity.x >> shot.velocity.y))
        {
            return false;
        }
    }

    // Снаряды противников
    if (!(file >> count) || count > MAX_OBJECTS)
        return false;

    loadedData.enemyShots.resize(count);

    for (SaveShot &shot : loadedData.enemyShots)
    {
        if (!(file >> shot.position.x >> shot.position.y >> shot.velocity.x >> shot.velocity.y))
        {
            return false;
        }
    }

    // Выпавшие предметы
    if (!(file >> count) || count > MAX_OBJECTS)
        return false;

    loadedData.drops.resize(count);

    for (SaveDrop &drop : loadedData.drops)
    {
        int type = 0;

        if (!(file >> drop.position.x >> drop.position.y >> type >> drop.animationTime))
        {
            return false;
        }

        if (type < 0 || type > 1)
            return false;

        drop.type = static_cast<SaveDropType>(type);
    }

    // Передаём данные только после успешного чтения
    data = loadedData;

    return true;
}

// =====================================
// ПРОВЕРКА НАЛИЧИЯ СОХРАНЕНИЯ
// =====================================

bool SaveSystem::saveExists()
{
    std::ifstream file(SAVE_FILE);

    if (!file.is_open())
        return false;

    int version = 0;

    return static_cast<bool>(file >> version) &&
           version == SAVE_VERSION;
}

// =====================================
// УДАЛЕНИЕ СОХРАНЕНИЯ
// =====================================

void SaveSystem::deleteSave()
{
    std::remove(SAVE_FILE);
}

// =====================================
// СОХРАНЕНИЕ ОТКРЫТЫХ РАУНДОВ
// =====================================

bool SaveSystem::saveProgress(int maxUnlockedRound)
{
    if (maxUnlockedRound < 1 || maxUnlockedRound > 5)
        return false;

    std::ofstream file(PROGRESS_FILE);

    if (!file.is_open())
        return false;

    file << maxUnlockedRound << '\n';

    return file.good();
}

// =====================================
// ЗАГРУЗКА ОТКРЫТЫХ РАУНДОВ
// =====================================

bool SaveSystem::loadProgress(int& maxUnlockedRound)
{
    std::ifstream file(PROGRESS_FILE);

    if (!file.is_open())
        return false;

    int loadedRound = 1;

    if (!(file >> loadedRound))
        return false;

    if (loadedRound < 1 || loadedRound > 5)
        return false;

    maxUnlockedRound = loadedRound;

    return true;
}

// =====================================
// СБРОС ПРОГРЕССА
// =====================================

void SaveSystem::resetProgress()
{
    saveProgress(1);
}