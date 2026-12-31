#include "game.h"
#include "audio.h"
#include <iostream>
#include <cstdlib>
double mouseX = -1, mouseY = -1;
bool mousePressed = false;
void playSound(Sound) {}
static void check(bool value, const char* description)
{
    if (!value) { std::cerr << "FAIL: " << description << '\n'; std::exit(1); }
    std::cout << "PASS: " << description << '\n';
}
int main()
{
    resetGame(true);
    check(screen == Screen::Cutscene, "start enters cutscene");
    resetGame(false);
    check(screen == Screen::Playing && beerCount == 30 && waveIndex == 0 && units.empty(), "reset initial game state");
    check(friendly(Kind::Jack) && !friendly(Kind::Smoke), "unit factions");
    check(maxHealth(Kind::Sawyer) == 7 && movementSpeed(Kind::Sawyer) == 0, "shield unit stats");
    updateGame(.7f);
    check(enemiesSpawned == 1 && units.size() == 1 && !friendly(units[0].kind), "enemy spawning");
    resetGame(false);
    spawnTimer = 100;
    spawnUnit(Kind::Jack, 0, 300);
    beerPickups.push_back({0, 300});
    updateGame(.01f);
    check(beerCount == 40 && beerPickups.empty(), "beer collection");
    resetGame(false); spawnTimer = 100;
    spawnUnit(Kind::Jack, 0, 300); spawnUnit(Kind::Ben, 0, 320);
    updateGame(.01f);
    check(units[1].healthPoints < maxHealth(Kind::Ben), "melee collision");
    resetGame(false); spawnTimer = 100;
    spawnUnit(Kind::Ben, 0, 141);
    updateGame(.01f);
    check(screen == Screen::Lost, "camp overrun");
    resetGame(false);
    enemiesSpawned = enemiesPerWave[0]; updateGame(.01f);
    check(waveIndex == 1 && enemiesSpawned == 0, "wave transition");
    waveIndex = 2; enemiesSpawned = enemiesPerWave[2]; updateGame(.01f);
    check(screen == Screen::Won, "final wave victory");
    vertices.clear(); drawRectangle(10, 10, 20, 30, white);
    check(vertices.size() == 6, "rectangle uses two triangles");
    vertices.clear(); drawEllipse(0, 0, 10, 10, white, 12);
    check(vertices.size() == 36, "ellipse triangle tessellation");
    return 0;
}
