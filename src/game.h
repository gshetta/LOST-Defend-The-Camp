#pragma once

struct GLFWwindow;
#include <array>
#include <string>
#include <vector>

constexpr float PI = 3.14159265f, WORLD_W = 1280, WORLD_H = 720;
struct Color
{
    float r, g, b;
};
extern const Color white, ink, sand;
struct Vertex
{
    float x, y, z, r, g, b;
};
extern std::vector<Vertex> vertices;
extern double mouseX, mouseY;
extern bool mousePressed;

bool drawButton(const std::string &label, float x, float y, float w, float h);

enum class Screen
{
    Menu,
    SoundSettings,
    Cutscene,
    Playing,
    Paused,
    Won,
    Lost
};
enum class Kind
{
    Jack,
    Kate,
    Sawyer,
    Widmore,
    Ben,
    Smoke
};
struct Unit
{
    int id, lane;
    Kind kind;
    float x;
    int healthPoints;
    float attackCooldown = 0, jumpTime = -1;
    bool ducking = false, moving = false;
};
struct Projectile
{
    bool friendly;
    int lane;
    float x;
    bool high;
};
struct Beer
{
    int lane;
    float x;
};
constexpr int LANE_COUNT = 3;
constexpr float LANE_HEIGHT = 160, LANE_BOTTOM_OFFSET = 12, GAME_SCALE = .72f;
extern const std::array<float, LANE_COUNT> laneFeet;
extern const std::array<int, 3> survivorPrices, enemiesPerWave;
extern const std::array<const char *, 3> survivorNames;
extern Screen screen;
extern std::vector<Unit> units;
extern std::vector<Projectile> projectiles;
extern std::vector<Beer> beerPickups;
extern std::array<int, LANE_COUNT> laneSelectionOrder;
extern int selectionOrder, beerCount, waveIndex, enemiesSpawned;
extern float cutsceneTime, gameTime, messageTimer;
extern float spawnTimer;
extern std::string message;

void drawTriangle(float ax, float ay, float bx, float by, float cx, float cy, Color color);
void drawRectangle(float x, float y, float w, float h, Color color);
void drawEllipse(float x, float y, float rx, float ry, Color color, int sides = 20);
void drawLine(float ax, float ay, float bx, float by, float thickness, Color color);
void drawText(const std::string &label, float x, float y, float size, Color color = white);
float textWidth(const std::string &label, float size);
void drawCenteredText(const std::string &label, float y, float size, Color color = white);
bool mouseInside(float x, float y, float w, float h);

bool friendly(Kind kind);
int maxHealth(Kind kind);
float jumpHeight(const Unit &unit);
float movementSpeed(Kind kind);
void spawnUnit(Kind kind, int lane, float x);
void resetGame(bool playIntro);
int hoveredLane();
bool canBuySurvivor(int type);
int mostRecentlySelectedLane();
void placeSurvivor(int type, int lane);
void setDucking(bool down);
void keyCallback(GLFWwindow *, int key, int, int action, int);
void focusCallback(GLFWwindow *, int focused);
void updateGame(float deltaTime);

void drawTent(float x, float y, float scale);
void drawCampfire(float x, float y, float scale = 1);
void drawVillageHouse(float x, float y, float scale);
void drawPlaneWreckage(float x, float y, float scale);
void drawBeerCan(float x, float y, float scale);
void drawEnvironment(bool lanes = true);
void drawCharacter(const Unit &unit, float feet, float t, float scale = 1, bool gray = false, bool health = true, bool showShield = true);

void drawPlaying();
void drawMenu(GLFWwindow *window);
void drawPauseOrResultMenu(float deltaTime);
void drawSpeechBubble(float mouthX, float mouthY, float offset, Color border,
                  const std::string &firstLine, const std::string &secondLine = "");
void drawCutscene();
