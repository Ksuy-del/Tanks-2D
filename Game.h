#pragma once

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <SFML/System.hpp>

#include <vector>
#include <cmath>

#include <random>
#include <optional>
#include <string>

#include "Config.h"
#include "SaveSystem.h"

// Состояния игры
enum class GameState
{
    TitleScreen,
    MainMenu,
    Settings,
    RoundSelect,
    RoundIntro,
    Playing,
    GameOver,
    Winner
};

// Состояния анимации танков
enum class TankScene
{
    MovingToCollision,
    Explosion,
    MovingRandom
};

// Структура энергетического снаряда
struct EnergyBolt
{
    sf::Vector2f position;
    sf::Vector2f velocity;
    int targetTank;
};

// Снаряд игрока
struct PlayerShot
{
    sf::Vector2f position;
    sf::Vector2f velocity;
};

// Вражеские снаряды
struct EnemyShot
{
    sf::Vector2f position;
    sf::Vector2f velocity;
};

// Вражеский танк
struct EnemyTank
{
    sf::Vector2f position;

    float angle = 0.f;
    float speed = 65.f;

    float fireTimer = 0.f;

    int health = 1;
};

// Перекати-поле
struct Tumbleweed
{
    sf::Vector2f position{-45.f, HEIGHT * 0.55f};

    float speed = 65.f;
    float rotation = 0.f;
    float rotationSpeed = 140.f;

    float animationTime = 0.f;
};

// Дроп боеприпасов и жизней
enum class DropType
{
    ExtraLife,
    Ammo
};

struct DropItem
{
    sf::Vector2f position;
    DropType type;
    float animationTime = 0.f;
};

class Game
{
private:
    // Окно
    sf::RenderWindow window;

    // Ресурсы
    sf::Font font;
    sf::Music music;

    // Громкость музыки
    float musicVolume = 40.f;

    // Тексты
    sf::Text title;
    sf::Text subtitle;
    sf::Text prompt;

    // Тексты главного меню
    sf::Text continueButton;
    sf::Text newGameButton;
    sf::Text settingsButton;
    sf::Text exitButton;
    sf::Text roundSelectButton;

    // Тексты настроек
    sf::Text settingsTitle;
    sf::Text volumeText;
    sf::Text volumeHelp;
    sf::Text backButton;

    // Тексты выбора раундов
    sf::Text roundSelectTitle;
    sf::Text round1Button;
    sf::Text round2Button;
    sf::Text round3Button;
    sf::Text round4Button;
    sf::Text round5Button;
    sf::Text roundSelectBackButton;

    // Тексты игрового экрана
    sf::Text playingTitle;
    sf::Text playingHint;

    // Тексты экрана подготовки к раунду
    sf::Text roundText;
    sf::Text readyText;
    sf::Text countdownText;

    sf::Text livesText;
    sf::Text ammoText;
    sf::Text scoreText;
    sf::Text timerText;

    // Добавление камеры
    sf::View worldView;

    // Состояние игры
    GameState gameState = GameState::TitleScreen;
    int selectedButton = 0;

    // Текущий раунд
    int currentRound = 1;
    int maxUnlockedRound = 1;
    int selectedRound = 1;

    // Состояние анимации танков
    TankScene tankScene = TankScene::MovingRandom;

    // Время
    sf::Clock clock;
    float totalTime = 0.f;

    // Координаты танков
    float tank1X = 200.f;
    float tank2X = 1500.f;

    float tank1Y = 485.f;
    float tank2Y = 485.f;

    // Параметры вертикального движения
    float tank1Phase = 0.f;
    float tank2Phase = 3.14f;

    float verticalAmplitude = 8.f;
    float verticalFrequency = 1.2f;

    // Направления движения
    float tank1Direction = 1.f;
    float tank2Direction = -1.f;

    const float tankSpeed = TANK_SPEED;

    // Взрыв
    float explosionTime = 0.f;
    float explosionX = 0.f;
    float explosionY = 0.f;

    // Смена направлений танков
    float randomDirectionTimer = 0.f;

    // Углы поворота башен
    float tank1TurretAngle = 0.f;
    float tank2TurretAngle = 180.f;

    // Угол поворота корпуса
    float playerBodyAngle = 0.f;

    // Анимация гусениц
    float trackAnimation = 0.f;

    // Энергетические снаряды
    std::vector<EnergyBolt> projectiles;

    // Игрок
    float playerX = 850.f;
    float playerY = 485.f;

    float playerTurretAngle = 0.f;
    float playerSpeed = 150.f;

    // Подготовка к раунду
    float introTimer = 0.f;
    int countdownNumber = 3;

    // Жизни и боеприпасы
    int playerLives = 3;
    int playerAmmo = 20;

    // Снаряды игрока
    std::vector<PlayerShot> playerShots;

    // Дроп
    std::vector<DropItem> drops;
    void renderDrops();

    // Интервал между выстрелами
    float playerFireTimer = 0.f;
    float playerFireInterval = 0.35f;

    // Таймеры стрельбы
    float tank1FireTimer = 0.f;
    float tank2FireTimer = 1.f;

    // Интервал между выстрелами
    float fireInterval = 2.f;

    // Информация о раунде
    int playerScore = 0;
    float roundTime = 180.f;
    bool roundActive = false;

    // Генератор случайных чисел
    std::mt19937 randomGenerator;
    std::uniform_int_distribution<int> randomSign{0, 1};

    // Вражеские танки
    std::vector<EnemyTank> enemyTanks;

    int enemiesSpawned = 0;
    int enemiesDestroyed = 0;

    float enemySpawnTimer = 0.f;
    float nextEnemySpawnTime = 3.f;

    bool nextSpawnIsGroup = false;

    // Позволить противника  стрелять
    // с интервалом и не отнимать
    // все жизни игрока сразу
    std::vector<EnemyShot> enemyShots;

    float enemyFireTime = 0.f;
    float enemyFireInterval = 2.5f;
    float playerHitCooldown = 0.f;

    // Декоративное перекати-поле второго раунда
    Tumbleweed tumbleweed;

    // Система сохрания
    void saveCurrentGame();
    bool loadSavedGame();

    // Методы обработки игры
    void processEvents();
    void update(float deltaTime);
    void render();

    // Перекати-поле
    void updateTumbleweed(float deltaTime);
    void renderTumbleweed();

    // Инициализация текстов
    void initializeTexts();

    // Отрисовка экранов
    void renderTitleScreen();
    void renderMenu();
    void renderSettings();
    void renderPlaying();
    void renderRoundSelect();

    void renderTankBackground();
    void updatePlayer(float deltaTime);

    void renderHUD();

    void startRoundIntro(bool newGame = false);
    void updateRoundIntro(float deltaTime);
    void renderRoundIntro();

    void updateEnemies(float deltaTime);
    void spawnEnemies();
    void renderEnemies();

    void renderGameOver();
    void renderWinner();

public:
    Game();
    void run();
};