#include "game.h"
#include "audio.h"
#include <algorithm>
#include <cmath>

void drawPlaying()
{
    drawEnvironment();
    int hover = hoveredLane();
    if (mousePressed && hover >= 0)
    {
        if (laneSelectionOrder[hover])
            laneSelectionOrder[hover] = 0;
        else
            laneSelectionOrder[hover] = ++selectionOrder;
        playSound(Sound::Select);
    }
    int placementTargetLane = mostRecentlySelectedLane();
    for (int i = 0; i < LANE_COUNT; i++)
        if (laneSelectionOrder[i] || hover == i)
        {
            Color outlineColor{.42f, .94f, 1.0f};
            Color beach{.70f, .86f, .84f};
            Color grass{.31f, .66f, .61f};
            if (laneSelectionOrder[i])
            {
                outlineColor = {1.0f, .83f, .27f};
                beach = {1.0f, .86f, .55f};
                grass = {.67f, .70f, .33f};
            }
            float y = laneFeet[i] - LANE_BOTTOM_OFFSET;
            drawRectangle(145, y, 490, LANE_HEIGHT, beach);
            drawRectangle(635, y, 605, LANE_HEIGHT, grass);
            const float edge = 5;
            drawRectangle(145, y, 1095, edge, outlineColor);
            drawRectangle(145, y + LANE_HEIGHT - edge, 1095, edge, outlineColor);
            drawRectangle(145, y, edge, LANE_HEIGHT, outlineColor);
            drawRectangle(1240 - edge, y, edge, LANE_HEIGHT, outlineColor);
            std::string label = "SELECT";
            if (i == placementTargetLane)
                label = "PLACE HERE";
            else if (laneSelectionOrder[i])
                label = "SELECTED";
            drawRectangle(153, y + LANE_HEIGHT - 29, textWidth(label, 1.8f) + 18, 20, ink);
            drawText(label, 162, y + LANE_HEIGHT - 26, 1.8f, outlineColor);
        }
    for (int i = 0; i < LANE_COUNT; i++)
    {
        drawVillageHouse(1165, laneFeet[i] + 12, .48f);
        for (int j = 0; j < 3; j++)
            drawEllipse(1161 + j * 22.0f, laneFeet[i] + 8, 12, 6, {.23f, .39f, .19f}, 9);
    }
    for (size_t pickupIndex = 0; pickupIndex < beerPickups.size(); pickupIndex++)
    {
        const Beer &beer = beerPickups[pickupIndex];
        drawBeerCan(beer.x, laneFeet[beer.lane] + 1, .8f);
    }
    for (size_t unitIndex = 0; unitIndex < units.size(); unitIndex++)
    {
        const Unit &unit = units[unitIndex];
        drawCharacter(unit, laneFeet[unit.lane], gameTime, GAME_SCALE);
    }
    for (size_t projectileIndex = 0; projectileIndex < projectiles.size(); projectileIndex++)
    {
        const Projectile &projectile = projectiles[projectileIndex];
        float height = 21;
        if (projectile.friendly)
            height = 65;
        else if (projectile.high)
            height = 83;
        float y = laneFeet[projectile.lane] + height * GAME_SCALE;
        if (projectile.friendly)
        {
            drawLine(projectile.x - 13, y, projectile.x - 5, y, 3, ink);
            drawTriangle(projectile.x - 5, y - 3, projectile.x + 11, y, projectile.x - 5, y + 3, {.86f, .91f, .90f});
        }
        else if (projectile.high)
        {
            drawLine(projectile.x, y, projectile.x + 14, y, 3, {1.0f, .42f, .06f});
        }
        else
            drawEllipse(projectile.x, y, 7, 5, {.39f, .42f, .35f}, 7);
    }
    drawRectangle(0, 622, 1280, 98, ink);
    drawText("LOST", 22, 667, 5);
    drawText("DEFEND THE CAMP", 24, 642, 1.45f, {.73f, .72f, .53f});
    drawBeerCan(240, 657, 1.35f);
    drawText(std::to_string(beerCount), 262, 674, 3);
    drawText("DHARMA BEER", 263, 650, 1.25f);
    for (int survivorIndex = 0; survivorIndex < 3; survivorIndex++)
    {
        float x = 423 + survivorIndex * 176.0f;
        bool unlocked = canBuySurvivor(survivorIndex), hover = unlocked && mouseInside(x, 635, 162, 74);
        Color border{.36f, .43f, .37f};
        if (hover)
            border = {.86f, .78f, .44f};
        drawRectangle(x - 2, 633, 166, 78, border);
        Color fill{.20f, .21f, .20f};
        if (unlocked)
            fill = {.17f, .29f, .27f};
        drawRectangle(x, 635, 162, 74, fill);
        Unit portrait{0, 0, Kind(survivorIndex), x + 28, maxHealth(Kind(survivorIndex))};
        drawCharacter(portrait, 638, gameTime, .48f, !unlocked, false);
        Color label = white;
        if (!unlocked)
            label = {.48f, .48f, .46f};
        drawText(survivorNames[survivorIndex], x + 61, 683, 1.9f, label);
        const char *roles[] = {"MELEE", "KNIVES", "SHIELD"};
        drawText(roles[survivorIndex], x + 61, 664, 1.2f, label);
        drawText(std::to_string(survivorPrices[survivorIndex]) + " BEER", x + 61, 645, 1.4f, label);
        if (!unlocked)
        {
            if (waveIndex == 0 && survivorIndex != 0)
                drawText("WAVE 2", x + 61, 637, .8f, label);
            else
                drawText("LOCKED", x + 61, 637, .8f, label);
        }
        if (hover && mousePressed)
        {
            if (placementTargetLane >= 0)
                placeSurvivor(survivorIndex, placementTargetLane);
            else
            {
                message = "LEFT CLICK A LANE FIRST";
                messageTimer = 3;
            }
        }
    }
    drawText("WAVE " + std::to_string(waveIndex + 1) + " / 3", 1010, 678, 2.2f);
    drawText("SPAWNED " + std::to_string(enemiesSpawned) + " / " + std::to_string(enemiesPerWave[waveIndex]), 1010, 650, 1.4f);
    drawRectangle(0, 0, 1280, 65, ink);
    drawCenteredText("LEFT CLICK LANE | CLICK CARD TO PLACE | W: JUMP | S: DUCK | ESC: PAUSE", 39, 1.5f);
    std::string hint = "PROTECT THE CAMP - COLLECT BEER BY WALKING OVER IT";
    if (messageTimer > 0)
        hint = message;
    drawCenteredText(hint, 14, 1.4f, {.87f, .77f, .47f});
}
