#include "Game.h"
#include "Battlefield.h"
#include "SaveSystem.h"
#include "Menu.h"

#include <iostream>

Game::Game()
    : title(font, "TANKS 2D", 110),
      subtitle(font, "BATTLEFIELD", 36),
      prompt(font, "PRESS ANY KEY TO CONTINUE", 36),

      continueButton(font, "CONTINUE", 48),
      newGameButton(font, "NEW GAME", 48),
      settingsButton(font, "SETTINGS", 48),
      exitButton(font, "EXIT", 48),

      settingsTitle(font, "SETTINGS", 76),
      volumeText(font, "MUSIC VOLUME: 40", 38),
      volumeHelp(font, "LEFT / RIGHT - CHANGE VOLUME", 28),
      backButton(font, "BACK", 42),

      roundSelectTitle(font, "SELECT ROUND", 76),
      round1Button(font, "ROUND 1", 48),
      round2Button(font, "ROUND 2", 48),
      round3Button(font, "ROUND 3", 48),
      round4Button(font, "ROUND 4", 48),
      round5Button(font, "ROUND 5", 48),
      roundSelectBackButton(font, "BACK", 42),

      playingTitle(font, "GAME STARTED", 64),
      playingHint(font, "Press ESC to return to menu", 30),

      roundText(font, "TANKS 2D", 75),
      readyText(font, "ROUND 1", 55),
      countdownText(font, "3", 100),

      livesText(font, "LIVES: 3", 28),
      ammoText(font, "AMMO: 20", 28),
      scoreText(font, "SCORE: 0", 28),
      timerText(font, "TIME: 03:00", 28),

      randomGenerator(std::random_device{}())
{
    window.create(
        sf::VideoMode({WIDTH, HEIGHT}),
        "TANKS 2D",
        sf::Style::Default,
        sf::State::Fullscreen);
    worldView = window.getDefaultView();

    window.setFramerateLimit(60);
    window.setVerticalSyncEnabled(true);
    initializeBattlefield();

    // =====================================
    // ЗАГРУЗКА И ЗАПУСК МУЗЫКИ
    // =====================================

    if (!music.openFromFile("assets/menu_music.ogg"))
    {
        std::cerr << "ОШИБКА ЗАГРУЗКИ МУЗЫКИ!" << std::endl;
    }
    else
    {
        music.setLooping(true);
        music.setVolume(40.f);
        music.play();

        std::cout << "МУЗЫКА УСПЕШНО ЗАПУЩЕНА!" << std::endl;
    }

    // =========================
    // ЗАГРУЗКА ШРИФТА
    // =========================
    if (!font.openFromFile("assets/font.ttf"))
    {
        std::cerr << "ОШИБКА ЗАГРУЗКИ ШРИФТА!" << std::endl;
    }
    else
    {
        std::cout << "ШРИФТ УСПЕШНО ЗАГРУЖЕН!" << std::endl;
    }

    initializeTexts();

    // =====================================
    // ЗАГРУЗКА ПРОГРЕССА ОТКРЫТЫХ РАУНДОВ
    // =====================================

    if (!SaveSystem::loadProgress(maxUnlockedRound))
    {
        // Если файла прогресса нет или он повреждён,
        // оставляем открытым только первый раунд.
        maxUnlockedRound = 1;

        SaveSystem::saveProgress(maxUnlockedRound);
    }
}

void Game::initializeTexts()
{
    title.setStyle(sf::Text::Bold);
    title.setFillColor(sf::Color(220, 235, 140));
    title.setOutlineColor(sf::Color(25, 40, 20));
    title.setOutlineThickness(5.f);

    subtitle.setFillColor(sf::Color(200, 205, 170));

    prompt.setFillColor(sf::Color::White);

    settingsTitle.setFillColor(sf::Color(220, 235, 140));

    volumeText.setFillColor(sf::Color::White);
    volumeHelp.setFillColor(sf::Color(200, 205, 170));

    backButton.setFillColor(sf::Color::White);

    playingTitle.setFillColor(sf::Color(220, 235, 140));
    playingHint.setFillColor(sf::Color::White);

    roundSelectButton.setFillColor(sf::Color::White);
    continueButton.setFillColor(sf::Color::White);
    newGameButton.setFillColor(sf::Color::White);
    settingsButton.setFillColor(sf::Color::White);
    exitButton.setFillColor(sf::Color::White);

    roundSelectTitle.setFillColor(sf::Color(220, 235, 140));

    round1Button.setFillColor(sf::Color::White);
    round2Button.setFillColor(sf::Color::White);
    round3Button.setFillColor(sf::Color::White);
    round4Button.setFillColor(sf::Color::White);
    round5Button.setFillColor(sf::Color::White);

    roundSelectBackButton.setFillColor(sf::Color::White);
}

void Game::run()
{
    while (window.isOpen())
    {
        float deltaTime = std::min(
            clock.restart().asSeconds(),
            0.05f);

        totalTime += deltaTime;

        processEvents();

        if (!window.isOpen())
            break;

        update(deltaTime);

        // Управление видимостью курсора
        if (gameState == GameState::Playing ||
            gameState == GameState::RoundIntro)
        {
            window.setMouseCursorVisible(false);
        }
        else
        {
            window.setMouseCursorVisible(true);
        }

        render();

        window.display();
    }
}

void Game::startRoundIntro(bool newGame)
{

    // Проверяем допустимый номер раунда
    if (currentRound < 1 || currentRound > TOTAL_ROUNDS)
    {
        currentRound = 1;
    }

    // Если начинается новая игра — возвращаемся к первому раунду
    if (newGame)
    {
        currentRound = 1;
        playerScore = 0;
    }

    // Скорость игрока зависит от текущего раунда
    playerSpeed = (currentRound == 2) ? 190.f : 150.f;

    gameState = GameState::RoundIntro;
    introTimer = 0.f;
    countdownNumber = 3;

    // Подготовка игрока
    playerLives = 3;
    playerAmmo = 20;

    // Время зависит от текущего раунда
    roundTime = ROUND_TIMES[currentRound - 1];

    // Сбрасываем перекати-поле при начале второго раунда
    if (currentRound == 2)
    {
        tumbleweed.position = {-45.f, HEIGHT * 0.55f};
        tumbleweed.rotation = 0.f;
        tumbleweed.animationTime = 0.f;
    }

    // Сброс противников и снарядов
    enemyTanks.clear();
    enemyShots.clear();
    playerShots.clear();

    // Сброс таймеров появления
    playerHitCooldown = 0.f;
    enemySpawnTimer = 0.f;
    nextEnemySpawnTime = 1.f;

    // Сброс счётчиков противников
    enemiesSpawned = 0;
    enemiesDestroyed = 0;

    // Сброс чередования одиночного и группового появления
    nextSpawnIsGroup = false;
}

// =====================================
// СОХРАНЕНИЕ ТЕКУЩЕЙ ИГРЫ
// =====================================

void Game::saveCurrentGame()
{
    SaveData data;

    // Игрок
    data.playerX = playerX;
    data.playerY = playerY;

    data.playerTurretAngle = playerTurretAngle;
    data.playerBodyAngle = playerBodyAngle;
    data.trackAnimation = trackAnimation;

    data.playerLives = playerLives;
    data.playerAmmo = playerAmmo;
    data.playerScore = playerScore;

    // Раунд
    data.currentRound = currentRound;
    data.roundTime = roundTime;

    data.enemiesSpawned = enemiesSpawned;
    data.enemiesDestroyed = enemiesDestroyed;

    data.enemySpawnTimer = enemySpawnTimer;
    data.nextEnemySpawnTime = nextEnemySpawnTime;

    data.nextSpawnIsGroup = nextSpawnIsGroup;

    // Вражеские танки
    data.enemies.clear();

    for (const EnemyTank &enemy : enemyTanks)
    {
        SaveEnemyTank savedEnemy;

        savedEnemy.position = enemy.position;
        savedEnemy.angle = enemy.angle;
        savedEnemy.speed = enemy.speed;
        savedEnemy.fireTimer = enemy.fireTimer;
        savedEnemy.health = enemy.health;

        data.enemies.push_back(savedEnemy);
    }

    // Снаряды игрока
    data.playerShots.clear();

    for (const PlayerShot &shot : playerShots)
    {
        SaveShot savedShot;

        savedShot.position = shot.position;
        savedShot.velocity = shot.velocity;

        data.playerShots.push_back(savedShot);
    }

    // Снаряды противников
    data.enemyShots.clear();

    for (const EnemyShot &shot : enemyShots)
    {
        SaveShot savedShot;

        savedShot.position = shot.position;
        savedShot.velocity = shot.velocity;

        data.enemyShots.push_back(savedShot);
    }

    // Выпавшие предметы
    data.drops.clear();

    for (const DropItem &drop : drops)
    {
        SaveDrop savedDrop;

        savedDrop.position = drop.position;
        savedDrop.animationTime = drop.animationTime;

        if (drop.type == DropType::ExtraLife)
            savedDrop.type = SaveDropType::ExtraLife;
        else
            savedDrop.type = SaveDropType::Ammo;

        data.drops.push_back(savedDrop);
    }

    // Запись в файл
    if (SaveSystem::saveGame(data))
    {
        std::cout << "ИГРА УСПЕШНО СОХРАНЕНА!" << std::endl;
    }
    else
    {
        std::cerr << "ОШИБКА СОХРАНЕНИЯ ИГРЫ!" << std::endl;
    }
}

// =====================================
// ЗАГРУЗКА СОХРАНЁННОЙ ИГРЫ
// =====================================

bool Game::loadSavedGame()
{
    SaveData data;

    if (!SaveSystem::loadGame(data))
    {
        std::cout << "СОХРАНЕНИЕ НЕ НАЙДЕНО ИЛИ ПОВРЕЖДЕНО!"
                  << std::endl;

        return false;
    }

    // Игрок
    playerX = data.playerX;
    playerY = data.playerY;

    playerTurretAngle = data.playerTurretAngle;
    playerBodyAngle = data.playerBodyAngle;
    trackAnimation = data.trackAnimation;

    playerLives = data.playerLives;
    playerAmmo = data.playerAmmo;
    playerScore = data.playerScore;

    // Раунд
    currentRound = data.currentRound;

    // Проверяем и восстанавливаем прогресс открытых раундов
    if (currentRound > maxUnlockedRound)
    {
        maxUnlockedRound = currentRound;
        SaveSystem::saveProgress(maxUnlockedRound);
    }

    // Восстанавливаем декоративное перекати-поле
    if (currentRound == 2)
    {
        tumbleweed.position = {-45.f, HEIGHT * 0.55f};
        tumbleweed.rotation = 0.f;
        tumbleweed.animationTime = 0.f;
    }

    roundTime = data.roundTime;

    // Восстанавливаем скорость игрока
    playerSpeed = (currentRound == 2)
                      ? 190.f
                      : 150.f;

    enemiesSpawned = data.enemiesSpawned;
    enemiesDestroyed = data.enemiesDestroyed;

    enemySpawnTimer = data.enemySpawnTimer;
    nextEnemySpawnTime = data.nextEnemySpawnTime;

    nextSpawnIsGroup = data.nextSpawnIsGroup;

    // Восстановление вражеских танков
    enemyTanks.clear();

    for (const SaveEnemyTank &savedEnemy : data.enemies)
    {
        EnemyTank enemy;

        enemy.position = savedEnemy.position;
        enemy.angle = savedEnemy.angle;
        enemy.speed = savedEnemy.speed;
        enemy.fireTimer = savedEnemy.fireTimer;
        enemy.health = savedEnemy.health;

        enemyTanks.push_back(enemy);
    }

    // Восстановление снарядов игрока
    playerShots.clear();

    for (const SaveShot &savedShot : data.playerShots)
    {
        PlayerShot shot;

        shot.position = savedShot.position;
        shot.velocity = savedShot.velocity;

        playerShots.push_back(shot);
    } // Восстановление снарядов противников
    enemyShots.clear();

    for (const SaveShot &savedShot : data.enemyShots)
    {
        EnemyShot shot;

        shot.position = savedShot.position;
        shot.velocity = savedShot.velocity;

        enemyShots.push_back(shot);
    }

    // Восстановление выпавших предметов
    drops.clear();

    for (const SaveDrop &savedDrop : data.drops)
    {
        DropItem drop;

        drop.position = savedDrop.position;
        drop.animationTime = savedDrop.animationTime;

        if (savedDrop.type == SaveDropType::ExtraLife)
            drop.type = DropType::ExtraLife;
        else
            drop.type = DropType::Ammo;

        drops.push_back(drop);
    }

    // Сброс временных параметров
    playerHitCooldown = 0.f;
    playerFireTimer = 0.f;
    enemyFireTime = 0.f;

    // Возвращаемся непосредственно в игру
    introTimer = 0.f;
    countdownNumber = 0;

    roundActive = true;
    gameState = GameState::Playing;

    std::cout << "ИГРА УСПЕШНО ЗАГРУЖЕНА!" << std::endl;

    return true;
}