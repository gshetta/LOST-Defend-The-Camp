#include <GLFW/glfw3.h>
#include "game.h"
#include "audio.h"

constexpr float playerStartX = 145 + 27 * GAME_SCALE; // Body's left edge is at the grid boundary.

int hoveredLane()
{
    if (mouseX < 145 || mouseX > 1240)
        return -1;
    for (int i = 0; i < LANE_COUNT; i++)
    {
        if (mouseY >= laneFeet[i] - LANE_BOTTOM_OFFSET &&
            mouseY < laneFeet[i] - LANE_BOTTOM_OFFSET + LANE_HEIGHT)
            return i;
    }
    return -1;
}
bool canBuySurvivor(int survivorIndex)
{
    if (survivorIndex < 0 || survivorIndex >= 3)
        return false;
    if (waveIndex == 0 && survivorIndex != 0)
        return false;
    return beerCount >= survivorPrices[survivorIndex];
}

int mostRecentlySelectedLane()
{
    int targetLane = -1;
    int newestSelectionOrder = 0;
    for (int lane = 0; lane < LANE_COUNT; lane++)
    {
        if (laneSelectionOrder[lane] > newestSelectionOrder)
        {
            newestSelectionOrder = laneSelectionOrder[lane];
            targetLane = lane;
        }
    }
    return targetLane;
}

void placeSurvivor(int survivorIndex, int lane)
{
    if (!canBuySurvivor(survivorIndex) || lane < 0 || lane >= LANE_COUNT || !laneSelectionOrder[lane])
        return;
    const float laneMiddle = (145.0f + 1240.0f) / 2;
    float spawnX = playerStartX;
    if (Kind(survivorIndex) == Kind::Sawyer)
        spawnX = laneMiddle;
    spawnUnit(Kind(survivorIndex), lane, spawnX);
    beerCount -= survivorPrices[survivorIndex];
    playSound(Sound::Place);
    message = "SURVIVOR PLACED - DEFEND THE CAMP";
    messageTimer = 3;
}
void setDucking(bool duckKeyHeld)
{
    for (size_t unitIndex = 0; unitIndex < units.size(); unitIndex++)
    {
        Unit &unit = units[unitIndex];
        unit.ducking = false;
        if (friendly(unit.kind) && unit.kind != Kind::Sawyer && laneSelectionOrder[unit.lane] && duckKeyHeld && unit.jumpTime < 0)
            unit.ducking = true;
    }
}
void keyCallback(GLFWwindow *, int key, int, int action, int)
{
    if (action != GLFW_PRESS)
        return;
    if (key == GLFW_KEY_ESCAPE)
    {
        if (screen == Screen::Playing)
        {
            screen = Screen::Paused;
            setDucking(false);
        }
        else if (screen == Screen::Paused)
            screen = Screen::Playing;
    }
    if (screen == Screen::Playing && (key == GLFW_KEY_W || key == GLFW_KEY_UP))
    {
        for (size_t unitIndex = 0; unitIndex < units.size(); unitIndex++)
        {
            Unit &unit = units[unitIndex];
            if (friendly(unit.kind) && unit.kind != Kind::Sawyer && laneSelectionOrder[unit.lane] && unit.jumpTime < 0)
            {
                unit.ducking = false;
                unit.jumpTime = 0;
            }
        }
    }
}
void focusCallback(GLFWwindow *, int focused)
{
    if (!focused && screen == Screen::Playing)
    {
        screen = Screen::Paused;
        setDucking(false);
    }
}
