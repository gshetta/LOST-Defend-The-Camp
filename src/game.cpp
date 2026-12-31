#include "game.h"
#include <algorithm>
#include <cmath>

#include <random>

const std::array<float, LANE_COUNT> laneFeet{430, 260, 90};
const std::array<int, 3> survivorPrices{10, 20, 30};
const std::array<int, 3> enemiesPerWave{4, 7, 10};
const std::array<const char *, 3> survivorNames{"JACK", "KATE", "SAWYER"};
Screen screen = Screen::Menu;
std::vector<Unit> units;
std::vector<Projectile> projectiles;
std::vector<Beer> beerPickups;
std::array<int, LANE_COUNT> laneSelectionOrder{}; // Zero means off. Higher values were selected more recently.
int selectionOrder = 0;
int beerCount = 30, waveIndex = 0, enemiesSpawned = 0, nextId = 1;
float spawnTimer = .6f, cutsceneTime = 0, gameTime = 0, messageTimer = 0;
std::string message = "SELECT A LANE, THEN CLICK A SURVIVOR CARD";
std::mt19937 enemyRandomizer{std::random_device{}()};
bool friendly(Kind kind)
{
    return kind == Kind::Jack || kind == Kind::Kate || kind == Kind::Sawyer;
}
int maxHealth(Kind kind)
{
    if (kind == Kind::Sawyer || kind == Kind::Smoke)
        return 7;
    return 5;
}
float jumpHeight(const Unit &unit)
{
    if (unit.jumpTime < 0)
        return 0;
    return std::sin(std::min(unit.jumpTime / .85f, 1.0f) * PI) * 58;
}
float movementSpeed(Kind kind)
{
    if (kind == Kind::Sawyer)
        return 0;
    if (kind == Kind::Smoke)
        return 32;
    if (friendly(kind))
        return 34.0f;
    return 14.0f;
}
void spawnUnit(Kind kind, int lane, float x)
{
    units.push_back({nextId++, lane, kind, x, maxHealth(kind)});
}
void resetGame(bool playIntro)
{
    units.clear();
    projectiles.clear();
    beerPickups.clear();
    laneSelectionOrder.fill(0);
    selectionOrder = 0;
    beerCount = 30;
    waveIndex = 0;
    enemiesSpawned = 0;
    nextId = 1;
    spawnTimer = .6f;
    cutsceneTime = 0;
    gameTime = 0;
    messageTimer = 5;
    message = "SELECT LANES, THEN CLICK A SURVIVOR CARD";
    if (playIntro)
        screen = Screen::Cutscene;
    else
        screen = Screen::Playing;
}
