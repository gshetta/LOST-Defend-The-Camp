#include "game.h"
#include "audio.h"
#include <algorithm>
#include <cmath>

#include <glm/glm.hpp>

static glm::vec2 transformPlanePoint(float localX, float localY, float x, float y, float angle, float scale)
{
    float rotatedX = localX * std::cos(angle) - localY * std::sin(angle);
    float rotatedY = localX * std::sin(angle) + localY * std::cos(angle);
    return glm::vec2(x + rotatedX * scale, y + rotatedY * scale);
}

static void drawPlaneTriangle(float ax, float ay, float bx, float by, float cx, float cy, Color color, float x, float y,
                   float angle, float scale)
{
    glm::vec2 a = transformPlanePoint(ax, ay, x, y, angle, scale);
    glm::vec2 b = transformPlanePoint(bx, by, x, y, angle, scale);
    glm::vec2 c = transformPlanePoint(cx, cy, x, y, angle, scale);
    drawTriangle(a.x, a.y, b.x, b.y, c.x, c.y, color);
}

static void drawPlane(float x, float y, float angle, float scale)
{
    drawPlaneTriangle(-100, -15, 100, -15, 100, 15, {.84f, .87f, .85f}, x, y, angle, scale);
    drawPlaneTriangle(-100, -15, 100, 15, -100, 15, {.84f, .87f, .85f}, x, y, angle, scale);
    drawPlaneTriangle(100, -15, 126, 0, 100, 15, white, x, y, angle, scale);
    drawPlaneTriangle(-80, 15, -105, 65, -110, 15, {.23f, .39f, .49f}, x, y, angle, scale);
    drawPlaneTriangle(-15, 5, 45, 80, 40, 5, {.61f, .67f, .67f}, x, y, angle, scale);
    drawPlaneTriangle(-15, -5, 35, -65, 48, -5, {.68f, .73f, .71f}, x, y, angle, scale);
    for (int i = 0; i < 9; i++)
    {
        glm::vec2 a = transformPlanePoint(-75 + i * 18.0f, 7, x, y, angle, scale),
             b = transformPlanePoint(-68 + i * 18.0f, 7, x, y, angle, scale);
        drawLine(a.x, a.y, b.x, b.y, 5 * scale, ink);
    }
}
static void drawCharacterName(const std::string &name, float x, float y, Color color)
{
    const float size = 1.6f;
    float width = textWidth(name, size);
    drawRectangle(x - width / 2 - 6, y - 4, width + 12, 19, ink);
    drawText(name, x - width / 2, y, size, color);
}

void drawSpeechBubble(float mouthX, float mouthY, float offset, Color border,
                  const std::string &firstLine, const std::string &secondLine)
{
    const float size = 2.4f;
    const float bottom = 398;
    float width = std::max(textWidth(firstLine, size), textWidth(secondLine, size)) + 36;
    float height = 38;
    if (!secondLine.empty())
        height = 62;

    float left = std::max(16.0f, std::min(mouthX + offset - width / 2, WORLD_W - width - 16));
    float tail = std::max(left + 20, std::min(mouthX + offset * .65f, left + width - 20));
    drawTriangle(mouthX, mouthY, tail - 13, bottom + 3, tail + 13, bottom + 3, border);
    drawRectangle(left - 2, bottom - 2, width + 4, height + 4, border);
    drawRectangle(left, bottom, width, height, white);
    drawTriangle(mouthX, mouthY + 5, tail - 9, bottom + 3, tail + 9, bottom + 3, white);

    drawText(firstLine, left + 18, bottom + height - 26, size, ink);
    if (!secondLine.empty())
        drawText(secondLine, left + 18, bottom + 12, size, ink);
}

static void drawCutsceneBeach()
{
    drawRectangle(0, 0, WORLD_W, WORLD_H, {.45f, .68f, .75f});
    drawRectangle(0, 0, WORLD_W, 414, {.18f, .46f, .60f});
    drawRectangle(80, 0, WORLD_W - 80, 355, sand);
    drawTriangle(25, 0, 80, 355, 80, 0, sand);
    for (int i = 0; i < 5; i++)
    {
        float waveY = 60 + i * 65.0f;
        drawLine(0, waveY, 43 + i * 8.0f, waveY + 6, 3, white);
    }

    for (int i = 0; i < 4; i++)
    {
        float x = 1120 + i * 51.0f;
        float top = 400 + (i % 2) * 42.0f;
        drawRectangle(x, 178, 18, top - 178, {.26f, .22f, .14f});
        drawEllipse(x + 8, top, 49, 45, {.21f, .35f, .21f}, 12);
        drawEllipse(x + 15, 185, 38, 20, {.30f, .41f, .22f}, 12);
    }
}

void drawCutscene()
{
    float sceneTime = cutsceneTime;
    Color survivorLabel{.60f, .94f, .85f};
    Color attackerLabel{1.0f, .66f, .49f};

    if (sceneTime < 3.4f)
    {
        drawCutsceneBeach();
        float flightProgress = sceneTime / 3.4f;
        drawPlane(-180 + 680 * flightProgress, 620 - 370 * flightProgress, -.10f - .45f * flightProgress, 1.25f);
        for (int i = 0; i < 9; i++)
            drawEllipse(-200 + 680 * flightProgress - i * 20, 630 - 370 * flightProgress + i * 10,
                    13 + i * 3.0f, 11 + i * 2.0f, {.25f, .29f, .28f});
        drawCenteredText("OCEANIC FLIGHT 815", 655, 3);
        return;
    }

    if (sceneTime < 3.52f)
    {
        drawRectangle(0, 0, WORLD_W, WORLD_H, {1, .86f, .54f});
        return;
    }

    if (sceneTime < 9)
    {
        drawCutsceneBeach();
        drawPlaneWreckage(125, 222, 1.4f);
        float campSetupProgress = std::max(0.0f, std::min(1.0f, (sceneTime - 5) / 1.5f));
        if (sceneTime >= 5)
        {
            drawTent(340, 150, .2f + campSetupProgress * .8f);
            drawCampfire(688, 120, 1);
        }

        float flagY = 210 + campSetupProgress * 90;
        if (sceneTime >= 5)
        {
            drawLine(680, 150, 680, 321, 5, ink);
            drawTriangle(680, flagY, 733, flagY - 12, 680, flagY - 28, white);
        }

        for (int i = 0; i < 3; i++)
        {
            float x = 190 + i * 42.0f;
            drawEllipse(x, 176, 9, 11, {.66f, .48f, .33f}, 10);
            drawLine(x, 166, x, 142, 17, {.47f, .48f, .35f});
            drawLine(x - 4, 145, x - 8, 128, 5, ink);
            drawLine(x + 4, 145, x + 8, 128, 5, ink);
        }
        drawText("OTHER SURVIVORS", 166, 195, 1.6f, ink);
        if (sceneTime >= 5)
            drawCenteredText("BEACH CAMP", 630, 3);

        Unit kate{1, 0, Kind::Kate, 630 + std::max(0.0f, sceneTime - 7.55f) * 205, 5};
        Unit sawyer{2, 0, Kind::Sawyer, 485, 7};
        Unit jack{0, 0, Kind::Jack, 785 + std::max(0.0f, sceneTime - 7.1f) * 150, 5};
        bool hasDoor = sceneTime >= 8.15f;
        if (sceneTime >= 7.1f)
        {
            float step = std::min(1.0f, (sceneTime - 7.1f) / .65f);
            sawyer.x += 42 * step;
            sawyer.moving = step < 1;
        }
        sawyer.ducking = campSetupProgress < 1 || (sceneTime >= 7.75f && sceneTime < 8.45f);
        kate.moving = sceneTime >= 7.55f;
        jack.moving = sceneTime >= 7.1f;

        if (!hasDoor)
        {
            drawTriangle(553, 151, 621, 153, 608, 168, {.67f, .71f, .71f});
            drawTriangle(553, 151, 608, 168, 564, 170, {.81f, .84f, .80f});
            drawLine(567, 159, 605, 158, 2, ink);
        }
        drawCharacter(kate, 152, sceneTime, 1, false, false);
        drawCharacter(sawyer, 150, sceneTime, 1, false, false, hasDoor);
        drawCharacter(jack, 152, sceneTime, 1, false, false);
        drawCharacterName("KATE", kate.x, 270, survivorLabel);
        drawCharacterName("SAWYER", sawyer.x, 270, survivorLabel);
        drawCharacterName("JACK", jack.x, 270, survivorLabel);
        if (sceneTime >= 4.45f && sceneTime < 6.4f)
            drawSpeechBubble(jack.x + 14, 244, -90, survivorLabel, "EVERYONE, STAY CALM.",
                         "WE'LL GET OUT OF HERE.");
        else if (sceneTime >= 6.4f && sceneTime < 7.55f)
            drawSpeechBubble(jack.x + 14, 244, -90, survivorLabel, "I'LL LOOK FOR WATER.");
        else if (sceneTime >= 7.55f)
            drawSpeechBubble(kate.x + 14, 244, 75, survivorLabel, "I'M COMING WITH YOU.");
        return;
    }

    drawRectangle(0, 0, WORLD_W, WORLD_H, {.14f, .25f, .18f});
    drawRectangle(0, 0, WORLD_W, 215, {.31f, .34f, .19f});
    for (int i = 0; i < 13; i++)
    {
        float x = 20 + i * 102.0f;
        drawRectangle(x, 188, 26, 390, {.24f, .20f, .14f});
        drawEllipse(x + 16, 550, 90, 75, {.20f, .35f, .20f}, 12);
        drawEllipse(x + 42, 190, 54, 24, {.23f, .39f, .19f}, 12);
    }
    drawCenteredText("THE JUNGLE", 630, 3);

    float encounter = sceneTime - 9;
    float searchTime = std::min(encounter, 1.3f);
    float arrivalProgress = std::max(0.0f, std::min(1.0f, (sceneTime - 11.1f) / 1.65f));
    float retreatDistance = std::max(0.0f, sceneTime - 18) * 90;
    Unit jack{0, 0, Kind::Jack, 310 + searchTime * 125 - retreatDistance, 5};
    Unit kate{1, 0, Kind::Kate, 205 + searchTime * 125 - retreatDistance, 5};
    Unit sawyer{2, 0, Kind::Sawyer, -80 + 680 * arrivalProgress - retreatDistance, 7};
    Unit smoke{6, 0, Kind::Smoke, 950 - std::min(encounter, 2.5f) * 93, 7};
    Unit ben{4, 0, Kind::Ben, 1350 - 440 * arrivalProgress, 5};
    Unit widmore{5, 0, Kind::Widmore, 1430 - 380 * arrivalProgress, 5};
    jack.moving = encounter < 1.3f || sceneTime >= 18;
    kate.moving = jack.moving;
    sawyer.moving = arrivalProgress < 1 || sceneTime >= 18;
    ben.moving = arrivalProgress < 1 || sceneTime >= 18;
    widmore.moving = arrivalProgress < 1 || sceneTime >= 18;
    if (sceneTime >= 15.2f)
    {
        widmore.x -= std::min(sceneTime - 15.2f, 1.0f) * 38;

    }
    smoke.x -= retreatDistance * .65f;
    ben.x -= retreatDistance * .65f;
    widmore.x -= retreatDistance * .65f;

    drawCharacter(jack, 148, sceneTime, 1, false, false);
    drawCharacter(kate, 175, sceneTime, 1, false, false);
    drawCharacter(sawyer, 142, sceneTime, 1, false, false);
    drawCharacter(smoke, 135, sceneTime, 1.05f, false, false);
    drawCharacter(ben, 165, sceneTime, 1, false, false);
    drawCharacter(widmore, 155, sceneTime, 1, false, false);

    for (int i = 0; i < 3; i++)
    {
        float shotAge = sceneTime - retreatShotTimes[i];
        if (shotAge >= 0 && shotAge < .48f)
        {
            float muzzle = widmore.x - 54 + shotAge * 58.5f;
            float bullet = muzzle - shotAge * 1250;
            Color orange{1, .52f, .12f};
            drawLine(bullet, 248, bullet + 32, 248, 3, orange);
            if (shotAge < .10f)
                drawTriangle(muzzle, 240, muzzle, 255, muzzle - 30, 248, orange);
        }

        float throwAge = sceneTime - retreatThrowTimes[i];
        if (throwAge >= 0 && throwAge < .62f)
        {
            float flightProgress = throwAge / .62f;
            float rockX = ben.x - 36 + throwAge * 58.5f - flightProgress * 450;
            float rockY = 241 - 93 * flightProgress + 230 * flightProgress * (1 - flightProgress);
            drawEllipse(rockX, rockY, 8, 6, {.53f, .51f, .45f}, 7);
        }
    }

    drawRectangle(100, 492, 345, 35, ink);
    drawText("SURVIVORS - FRIENDLY", 118, 502, 2.5f, survivorLabel);
    drawRectangle(840, 492, 320, 35, ink);
    drawText("ATTACKERS - ENEMY", 858, 502, 2.5f, attackerLabel);
    drawCharacterName("JACK", jack.x, 267, survivorLabel);
    drawCharacterName("KATE", kate.x, 294, survivorLabel);
    if (arrivalProgress > .3f)
        drawCharacterName("SAWYER", sawyer.x, 261, survivorLabel);
    drawCharacterName("BLACK SMOKE", smoke.x, 242, attackerLabel);
    if (arrivalProgress > .65f)
    {
        drawCharacterName("BEN", ben.x, 284, attackerLabel);
        drawCharacterName("WIDMORE", widmore.x, 274, attackerLabel);
    }

    if (sceneTime >= 10.3f && sceneTime < 12.75f)
        drawSpeechBubble(jack.x + 14, 240, 85, survivorLabel, "LOOK OUT! WE NEED HELP!");
    else if (sceneTime >= 12.75f && sceneTime < 13.9f)
        drawSpeechBubble(sawyer.x + 14, 234, -85, survivorLabel, "GET BEHIND ME!");
    else if (sceneTime >= 13.9f && sceneTime < 15.2f)
        drawSpeechBubble(ben.x - 14, 257, -90, attackerLabel, "THEY CAME FROM THE BEACH.");
    else if (sceneTime >= 15.2f && sceneTime < 16.8f)
        drawSpeechBubble(widmore.x - 14, 247, -95, attackerLabel, "THEN TAKE THEIR CAMP.");
    else if (sceneTime >= 16.8f && sceneTime < 18)
        drawSpeechBubble(kate.x + 14, 267, 88, survivorLabel, "BACK TO THE BEACH!");
    else if (sceneTime >= 18)
        drawSpeechBubble(jack.x + 14, 240, 95, survivorLabel, "GET EVERYONE BEHIND", "THE WRECKAGE!");
}
