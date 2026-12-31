#include "game.h"
#include <algorithm>
#include <cmath>

static void drawPalmTree(float x, float y, float scale)
{
    drawLine(x, y, x + 12 * scale, y + 112 * scale, 12 * scale, {.34f, .23f, .13f});
    for (int i = 0; i < 5; i++)
    {
        float a = .3f + i * .65f;
        float tx = x + 12 * scale, ty = y + 112 * scale;
        float ex = tx + std::cos(a) * 73 * scale, ey = ty + std::sin(a) * 30 * scale;
        drawTriangle(tx, ty, ex, ey - 20 * scale, (tx + ex) / 2, ty + 25 * scale, {.16f, .36f, .16f});
    }
    drawTriangle(x + 12 * scale, y + 112 * scale, x - 58 * scale, y + 84 * scale, x - 20 * scale, y + 135 * scale,
        {.22f, .43f, .17f});
}
void drawTent(float x, float y, float scale)
{
    drawTriangle(x, y, x + 90 * scale, y, x + 46 * scale, y + 80 * scale, {.76f, .63f, .37f});
    drawTriangle(x + 46 * scale, y + 80 * scale, x + 90 * scale, y, x + 125 * scale, y + 8 * scale, {.56f, .46f, .27f});
    drawTriangle(x + 17 * scale, y, x + 72 * scale, y, x + 46 * scale, y + 64 * scale, {.15f, .17f, .13f});
    drawLine(x + 46 * scale, y, x + 46 * scale, y + 78 * scale, 3 * scale, {.41f, .30f, .17f});
    drawLine(x + 10 * scale, y, x - 5 * scale, y - 5 * scale, 2 * scale, white);
}
void drawCampfire(float x, float y, float scale)
{
    drawEllipse(x, y - 2 * scale, 26 * scale, 8 * scale, {.28f, .28f, .24f});
    for (int i = 0; i < 7; i++)
        drawEllipse(x + (i - 3) * 7 * scale, y - 3 * scale, 5 * scale, 4 * scale, {.43f, .43f, .36f}, 8);
    drawLine(x - 14 * scale, y, x + 13 * scale, y + 8 * scale, 6 * scale, {.27f, .16f, .08f});
    float h = 29 * scale;
    drawTriangle(x - 14 * scale, y + 3 * scale, x + 15 * scale, y + 3 * scale, x + 4 * scale, y + h, {.98f, .39f, .08f});
    drawTriangle(x - 8 * scale, y + 3 * scale, x + 8 * scale, y + 3 * scale, x - 2 * scale, y + h * .8f, {1, .79f, .19f});
}
void drawVillageHouse(float x, float y, float scale)
{
    drawRectangle(x, y, 112 * scale, 83 * scale, {.80f, .73f, .37f});
    for (int i = 1; i < 8; i++)
        drawLine(x, y + i * 10 * scale, x + 112 * scale, y + i * 10 * scale, 1 * scale, {.67f, .60f, .30f});
    drawTriangle(x - 10 * scale, y + 83 * scale, x + 122 * scale, y + 83 * scale, x + 62 * scale, y + 128 * scale, {.33f, .38f, .35f});
    drawRectangle(x + 47 * scale, y, 23 * scale, 44 * scale, {.31f, .35f, .28f});
    for (int i = 0; i < 2; i++)
    {
        float wx = x + (12 + i * 72) * scale;
        drawRectangle(wx - 3 * scale, y + 37 * scale, 22 * scale, 26 * scale, white);
        drawRectangle(wx, y + 40 * scale, 16 * scale, 20 * scale, {.28f, .48f, .50f});
        drawLine(wx + 8 * scale, y + 40 * scale, wx + 8 * scale, y + 60 * scale, 2 * scale, white);
    }
    drawRectangle(x - 5 * scale, y - 5 * scale, 122 * scale, 7 * scale, {.76f, .77f, .67f});
    drawLine(x, y + 3 * scale, x, y + 63 * scale, 4 * scale, white);
    drawLine(x + 110 * scale, y, x + 110 * scale, y + 63 * scale, 4 * scale, white);
    drawLine(x - 5 * scale, y + 63 * scale, x + 118 * scale, y + 63 * scale, 4 * scale, white);
}
static void drawWindmill(float x, float y, float scale)
{
    drawTriangle(x - 11 * scale, y, x + 11 * scale, y, x, y + 100 * scale, {.68f, .63f, .47f});
    drawRectangle(x - 7 * scale, y, 14 * scale, 27 * scale, {.28f, .26f, .19f});
    for (int i = 0; i < 4; i++)
    {
        float a = i * PI / 2;
        float dx = std::cos(a), dy = std::sin(a), cx = x, cy = y + 98 * scale;
        drawLine(cx, cy, cx + dx * 47 * scale, cy + dy * 47 * scale, 3 * scale, ink);
        drawLine(cx + dx * 20 * scale, cy + dy * 20 * scale, cx + dx * 45 * scale, cy + dy * 45 * scale, 10 * scale,
             {.85f, .83f, .67f});
    }
    drawEllipse(x, y + 98 * scale, 5 * scale, 5 * scale, ink);
}
void drawPlaneWreckage(float x, float y, float scale)
{
    drawRectangle(x, y, 132 * scale, 47 * scale, {.68f, .72f, .71f});
    drawTriangle(x, y + 47 * scale, x + 132 * scale, y + 47 * scale, x + 20 * scale, y + 64 * scale, {.85f, .87f, .82f});
    for (int i = 0; i < 6; i++)
        drawRectangle(x + (12 + i * 18) * scale, y + 19 * scale, 10 * scale, 17 * scale, {.22f, .31f, .33f});
    drawTriangle(x + 132 * scale, y, x + 155 * scale, y + 12 * scale, x + 132 * scale, y + 47 * scale, {.25f, .29f, .28f});
    drawLine(x + 138 * scale, y + 5 * scale, x + 138 * scale, y + 35 * scale, 3 * scale, {.54f, .55f, .49f});
    drawTriangle(x + 20 * scale, y, x - 25 * scale, y - 14 * scale, x + 65 * scale, y - 4 * scale, {.56f, .60f, .58f});
}
void drawBeerCan(float x, float y, float scale)
{
    drawRectangle(x - 7 * scale, y, 14 * scale, 24 * scale, {.88f, .82f, .62f});
    drawEllipse(x, y + 24 * scale, 7 * scale, 2 * scale, {.72f, .75f, .72f});
    drawRectangle(x - 7 * scale, y + 2 * scale, 14 * scale, 2 * scale, {.63f, .65f, .60f});
    drawEllipse(x, y + 13 * scale, 5.5f * scale, 6 * scale, ink, 8);
    drawEllipse(x, y + 13 * scale, 4 * scale, 4.5f * scale, white, 8);
    drawRectangle(x - 2 * scale, y + 10 * scale, 4 * scale, 6 * scale, ink);
}
void drawEnvironment(bool showLanes)
{
    drawRectangle(0, 0, 1280, 720, {.27f, .52f, .60f});
    drawRectangle(0, 0, 45, 600, {.12f, .49f, .62f});
    for (int i = 0; i < 13; i++)
        drawLine(0, i * 49.0f, 43, i * 49.0f + 7, 2, {.48f, .75f, .73f});
    drawRectangle(45, 0, 590, 610, sand);
    drawRectangle(635, 0, 645, 610, {.36f, .49f, .22f});
    for (int i = 0; i < 18; i++)
    {
        float y = i * 35.0f;
        drawTriangle(600, y, 680, y + 30, 600, y + 60, {.68f, .64f, .35f});
    }
    for (int i = 0; i < 26; i++)
    {
        float x = i * 53.0f;
        drawRectangle(x, 530, 12, 100, {.23f, .29f, .17f});
        drawEllipse(x + 3, 620.0f + (i % 3) * 9, 42, 54, {.13f, .28f, .19f}, 9);
        drawEllipse(x + 20, 583, 35, 45, {.18f, .34f, .20f}, 9);
    }
    drawVillageHouse(1035, 527, .72f);
    drawVillageHouse(1160, 520, .83f);
    drawWindmill(983, 540, .65f);
    drawPalmTree(76, 515, .80f);
    drawPlaneWreckage(170, 530, .88f);
    drawTent(355, 532, .65f);
    drawCampfire(458, 544, .8f);
    if (!showLanes)
        return;
    for (int i = 0; i < LANE_COUNT; i++)
    {
        float y = laneFeet[i];
        drawRectangle(145, y - LANE_BOTTOM_OFFSET, 1095, 4, {.54f, .51f, .30f});
        drawRectangle(145, y - 11, 490, 35, {.85f, .75f, .52f});
        drawRectangle(635, y - 11, 605, 35, {.42f, .53f, .26f});
        for (int j = 0; j < 23; j++)
        {
            float x = 160 + j * 46.0f;
            if (x < 630)
                drawEllipse(x, y - 4, 3, 1.4f, {.69f, .59f, .38f}, 6);
            else
            {
                drawLine(x, y - 5, x + 3, y + 3, 2, {.27f, .42f, .20f});
                drawLine(x + 3, y - 5, x + 8, y + 1, 2, {.27f, .42f, .20f});
            }
        }
        drawRectangle(115, y - LANE_BOTTOM_OFFSET, 26, LANE_HEIGHT, {.20f, .29f, .24f});
        drawRectangle(119, y - LANE_BOTTOM_OFFSET + 3, 4, LANE_HEIGHT - 6, {.47f, .49f, .30f});
        drawText(std::to_string(i + 1), 125, y + 64, 1.5f, white);
        if (i == 1)
        {
            drawTent(48, y + 5, .50f);
            drawCampfire(79, y + 1, .48f);
        }
        if (i == 2)
            drawPlaneWreckage(47, y + 5, .43f);
        if (i == 0)
            drawPalmTree(28, y + 5, .66f);
    }
    drawText("CAMP", 18, 605, 2.4f, ink);
}
