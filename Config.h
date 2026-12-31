#pragma once 
#include <array>

constexpr int WIDTH = 1920;
constexpr int HEIGHT = 1080;

constexpr float TANK_WIDTH = 200.f;
constexpr float TANK_SPEED = 100.f;

constexpr float EXPLOSION_DURATION = 1.2f;

// ПЕРВЫЙ РАУНД

constexpr int ROUND_1_ENEMY_COUNT = 20;

constexpr float ROUND_1_TIME = 180.f;

constexpr float ROUND_1_ENEMY_SPEED = 65.f;

constexpr float ENEMY_SPAWN_MIN = 3.f;
constexpr float ENEMY_SPAWN_MAX = 6.f;


// ВТОРОЙ РАУНД — ПУСТЫНЯ
constexpr int ROUND_2_ENEMY_COUNT = 30;
constexpr float ROUND_2_TIME = 180.f;
constexpr float ROUND_2_ENEMY_SPEED = 75.f;
constexpr float ROUND_2_ENEMY_SPAWN_MIN = 2.5f;
constexpr float ROUND_2_ENEMY_SPAWN_MAX = 5.f;

// =====================================
// ОБЩИЕ ПАРАМЕТРЫ ПЯТИ РАУНДОВ
// =====================================

constexpr int TOTAL_ROUNDS = 5;

// Количество противников
constexpr std::array<int, TOTAL_ROUNDS> ROUND_ENEMY_COUNTS = {
    20, 30, 35, 40, 45
};

// Скорость противников
constexpr std::array<float, TOTAL_ROUNDS> ROUND_ENEMY_SPEEDS = {
    65.f, 75.f, 85.f, 95.f, 105.f
};

// Здоровье противников
constexpr std::array<int, TOTAL_ROUNDS> ROUND_ENEMY_HEALTH = {
    1, 2, 2, 3, 3
};

// Минимальная задержка появления противников
constexpr std::array<float, TOTAL_ROUNDS> ROUND_SPAWN_MIN = {
    3.f, 2.5f, 2.2f, 2.f, 1.8f
};

// Максимальная задержка появления противников
constexpr std::array<float, TOTAL_ROUNDS> ROUND_SPAWN_MAX = {
    6.f, 5.f, 4.5f, 4.f, 3.5f
};

// Продолжительность раундов
constexpr std::array<float, TOTAL_ROUNDS> ROUND_TIMES = {
    180.f, 180.f, 180.f, 180.f, 180.f
};