#include "game.h"
#include <algorithm>
#include <cmath>

Color characterColor(Color base, const Unit &unit, bool gray = false)
{
    if (gray)
    {
        float smokeShade = (base.r + base.g + base.b) / 3;
        return {smokeShade * .65f, smokeShade * .65f, smokeShade * .65f};
    }
    float damage = 1 - float(std::max(0, unit.healthPoints)) / maxHealth(unit.kind);
    return {base.r + (0.88f - base.r) * damage * .8f, base.g * (1 - damage * .8f),
            base.b * (1 - damage * .8f)};
}
void drawCharacter(const Unit &unit, float feet, float animationTime, float scale, bool gray, bool health, bool showShield)
{
    float x = unit.x, y = feet + jumpHeight(unit) * scale;
    float direction = 1;
    if (!friendly(unit.kind))
        direction = -1;
    float facing = direction * scale;
    if (unit.kind == Kind::Smoke)
    {
        drawEllipse(x, feet, 48 * scale, 8 * scale, {.22f, .26f, .20f});
        for (int i = 0; i < 31; i++)
        {
            float puffOffsetX = std::sin(i * 2.3f + animationTime * 1.7f) * (25 + i * .65f), puffHeight = 16 + (i % 6) * 12.0f;
            float smokeShade = .06f + (i % 5) * .025f;
            drawEllipse(x + facing * puffOffsetX, (y + (puffHeight + std::sin(animationTime * 4 + i) * 5) * scale),
                    scale * (12 + i % 7), scale * (11 + i % 5), characterColor({smokeShade, smokeShade + .012f, smokeShade + .015f}, unit, gray), 10);
        }
        for (int i = 0; i < 5; i++)
            drawLine(x + facing * 25, y + (25 + i * 8.0f) * scale,
                 x + facing * (65 + i * 3.0f),
                 (y + (25 + i * 8 + std::sin(animationTime * 5 + i) * 12) * scale), 4 * scale,
                 characterColor({.1f, .12f, .12f}, unit, gray));
    }
    else
    {
        Color skin = characterColor({.83f, .64f, .45f}, unit, gray), hair = characterColor({.17f, .12f, .08f}, unit, gray);
        Color trousers;
        if (unit.kind == Kind::Jack)
            trousers = {.22f, .36f, .48f};
        else if (unit.kind == Kind::Kate)
            trousers = {.26f, .35f, .20f};
        else if (unit.kind == Kind::Sawyer)
            trousers = {.65f, .57f, .39f};
        else
            trousers = {.20f, .23f, .22f};
        trousers = characterColor(trousers, unit, gray);
        Color shirt;
        if (unit.kind == Kind::Widmore)
            shirt = {.18f, .22f, .24f};
        else if (unit.kind == Kind::Ben)
            shirt = {.72f, .70f, .54f};
        else
            shirt = {.91f, .90f, .82f};
        shirt = characterColor(shirt, unit, gray);
        if (unit.kind == Kind::Sawyer)
            hair = characterColor({.43f, .30f, .14f}, unit, gray);
        if (unit.kind == Kind::Widmore)
            hair = characterColor({.62f, .64f, .58f}, unit, gray);
        bool ducking = unit.ducking;
        float shoulderHeight = 91, hipHeight = 43;
        if (ducking)
        {
            shoulderHeight = 64;
            hipHeight = 28;
        }
        float walkSwing = 4;
        if (unit.moving)
            walkSwing = std::sin(animationTime * 8 + unit.id) * 12;
        drawEllipse(x, feet, 25 * scale, 4 * scale, {.40f, .40f, .26f});
        drawLine(x + facing * -7, y + hipHeight * scale, x + facing * (-10 - walkSwing),
             y + 5 * scale, 11 * scale, trousers);
        drawLine(x + facing * 7, y + hipHeight * scale, x + facing * (12 + walkSwing),
             y + 5 * scale, 11 * scale, trousers);
        drawLine(x + facing * (-10 - walkSwing), y + 3 * scale,
             x + facing * (-1 - walkSwing), y + 3 * scale, 7 * scale,
             characterColor({.18f, .15f, .10f}, unit, gray));
        drawLine(x + facing * (12 + walkSwing), y + 3 * scale, x + facing * (22 + walkSwing),
             y + 3 * scale, 7 * scale, characterColor({.18f, .15f, .10f}, unit, gray));
        float shoulders = 18, waist = 13, hem = hipHeight;
        if (unit.kind == Kind::Kate)
        {
            shoulders = 10;
            waist = 8;
        }
        else if (unit.kind == Kind::Sawyer)
        {
            shoulders = 15;
            waist = 15;
            hem -= 7;
        }
        else if (unit.kind == Kind::Ben)
        {
            shoulders = 11;
            waist = 15;
            drawEllipse(x - facing * 15, y + (shoulderHeight - 28) * scale, 10 * scale, 17 * scale,
                    characterColor({.34f, .29f, .20f}, unit, gray), 12);
        }
        else if (unit.kind == Kind::Widmore)
        {
            shoulders = 22;
            waist = 19;
            hem -= 23;
        }
        float shoulderY = y + (shoulderHeight - 15) * scale;
        float hemY = y + hem * scale;
        drawTriangle(x - facing * waist, hemY, x + facing * waist, hemY, x - facing * shoulders, shoulderY, shirt);
        drawTriangle(x + facing * waist, hemY, x + facing * shoulders, shoulderY, x - facing * shoulders, shoulderY, shirt);
        if (unit.kind == Kind::Jack)
        {
            drawTriangle(x - facing * 9, shoulderY, x - facing * 2, shoulderY,
                x + facing * 3, shoulderY - 15 * scale, skin);
            drawTriangle(x + facing * 3, shoulderY - 15 * scale, x - facing * 1, shoulderY - 14 * scale,
                x + facing * 9, shoulderY - 25 * scale, skin);
        }
        else if (unit.kind == Kind::Kate)
        {
            drawLine(x - facing * 8, shoulderY, x + facing * 7, hemY + 2 * scale,
                 5 * scale, characterColor({.22f, .19f, .13f}, unit, gray));
        }
        else if (unit.kind == Kind::Widmore)
        {
            drawLine(x - facing * 11, shoulderY, x - facing * 7, shoulderY + 13 * scale, 8 * scale, shirt);
            drawLine(x + facing * 10, shoulderY, x + facing * 6, shoulderY + 11 * scale, 7 * scale, shirt);
            Color boot = characterColor({.09f, .10f, .10f}, unit, gray);
            drawRectangle(x + facing * (-10 - walkSwing) - 6 * scale, y, 12 * scale, 14 * scale, boot);
            drawRectangle(x + facing * (12 + walkSwing) - 6 * scale, y, 12 * scale, 14 * scale, boot);
            Color lapel = characterColor({.48f, .51f, .51f}, unit, gray);
            drawTriangle(x - facing * 12, shoulderY, x + facing * 8, shoulderY, x + facing * 2,
                y + (shoulderHeight - 41) * scale, lapel);
            drawLine(x + facing * 2, y + (shoulderHeight - 41) * scale, x + facing * 2, hemY, 2 * scale, ink);
        }
        else if (unit.kind == Kind::Sawyer)
        {
            Color vest = characterColor({.35f, .27f, .16f}, unit, gray);
            drawLine(x - facing * 10, shoulderY, x - facing * 11, hemY, 8 * scale, vest);
            drawLine(x + facing * 10, shoulderY, x + facing * 11, hemY, 8 * scale, vest);
            drawRectangle(x - 15 * scale, y + (hipHeight - 15) * scale, 11 * scale, 13 * scale,
                 characterColor({.48f, .41f, .25f}, unit, gray));
            drawRectangle(x + 4 * scale, y + (hipHeight - 15) * scale, 11 * scale, 13 * scale,
                 characterColor({.48f, .41f, .25f}, unit, gray));
        }
        if (unit.kind == Kind::Kate || unit.kind == Kind::Sawyer)
        {
            drawLine(x + facing * -10, y + (shoulderHeight - 14) * scale, x + facing * -6,
                 y + (shoulderHeight - 4) * scale, 4 * scale, shirt);
            drawLine(x + facing * 9, y + (shoulderHeight - 14) * scale, x + facing * 6,
                 y + (shoulderHeight - 4) * scale, 4 * scale, shirt);
            drawRectangle(x - 10 * scale, y + (hipHeight - 1) * scale, 20 * scale, 4 * scale,
                 characterColor({.28f, .25f, .17f}, unit, gray));
            drawLine(x + facing * -12, y + (hipHeight - 13) * scale, x + facing * -4,
                 y + (hipHeight - 13) * scale, 4 * scale, characterColor({.38f, .39f, .25f}, unit, gray));
        }
        drawLine(x, y + (shoulderHeight - 12) * scale, x,
             y + shoulderHeight * scale, 7 * scale, skin);
        drawEllipse(x, y + (shoulderHeight + 5) * scale, 11 * scale, 14 * scale, skin, 12);
        drawEllipse(x + facing * -3, y + (shoulderHeight + 14) * scale, 10 * scale, 7 * scale, hair, 10);
        drawTriangle(x + facing * 8, y + (shoulderHeight + 8) * scale, x + facing * 15,
            y + (shoulderHeight + 3) * scale, x + facing * 8, y + (shoulderHeight + 1) * scale, skin);
        drawEllipse(x + facing * 7, y + (shoulderHeight + 7) * scale, 1.4f * scale, 1.4f * scale, ink, 6);
        if (unit.kind == Kind::Ben)
        {
            drawLine(x - facing * 5, y + (shoulderHeight + 8) * scale, x + facing * 10,
                 y + (shoulderHeight + 8) * scale, 2 * scale, ink);
            drawEllipse(x + facing * 7, y + (shoulderHeight + 7) * scale, 4 * scale, 3 * scale, ink, 8);
            drawEllipse(x + facing * 7, y + (shoulderHeight + 7) * scale, 2 * scale, 1.5f * scale, skin, 8);
        }
        if (unit.kind == Kind::Kate)
        {
            drawEllipse(x + facing * -13, y + (shoulderHeight + 7) * scale, 8 * scale, 7 * scale, hair);
            drawLine(x + facing * -13, y + (shoulderHeight + 7) * scale, x + facing * -23,
                 y + (shoulderHeight - 8) * scale, 9 * scale, hair);
        }
        if (unit.kind == Kind::Sawyer)
            drawLine(x + facing * -9, y + (shoulderHeight + 13) * scale, x + facing * -12,
                 y + (shoulderHeight - 8) * scale, 9 * scale, hair);
        if (unit.kind == Kind::Jack || unit.kind == Kind::Sawyer)
            drawLine(x + facing * 1, y + (shoulderHeight - 5) * scale, x + facing * 8,
                 y + (shoulderHeight - 3) * scale, 3 * scale, hair);
        float attackSwing = 0;
        if (unit.attackCooldown > 0)
            attackSwing = std::sin(unit.attackCooldown * 14) * 8;
        float handY = shoulderHeight - 21 + attackSwing;
        drawLine(x + facing * -10, y + (shoulderHeight - 17) * scale, x + facing * -17,
             y + (shoulderHeight - 39) * scale, 7 * scale, skin);
        drawLine(x + facing * 10, y + (shoulderHeight - 17) * scale, x + facing * 24,
             y + handY * scale, 8 * scale, skin);
        drawLine(x + facing * 24, y + handY * scale, x + facing * 35,
             y + (handY + 3) * scale, 6 * scale, skin);
        if (unit.kind == Kind::Jack)
        {
            float sleeveX = x + facing * 18;
            float sleeveY = y + (shoulderHeight - 19 + attackSwing * .5f) * scale;
            drawLine(x + facing * 10, y + (shoulderHeight - 17) * scale, sleeveX, sleeveY, 12 * scale, shirt);
            drawTriangle(sleeveX - facing * 3, sleeveY + 5 * scale, sleeveX + facing * 3, sleeveY + 3 * scale,
                sleeveX - facing * 1, sleeveY - 2 * scale, skin);
        }
        else if (unit.kind == Kind::Widmore)
        {
            drawLine(x - facing * 10, y + (shoulderHeight - 17) * scale, x - facing * 17,
                 y + (shoulderHeight - 39) * scale, 12 * scale, shirt);
            drawLine(x + facing * 10, y + (shoulderHeight - 17) * scale, x + facing * 24,
                 y + handY * scale, 12 * scale, shirt);
            drawLine(x + facing * 24, y + handY * scale, x + facing * 32,
                 y + (handY + 2) * scale, 10 * scale, shirt);
            drawEllipse(x + facing * 35, y + (handY + 3) * scale, 3 * scale, 3 * scale, skin, 8);
        }
        if (unit.kind == Kind::Jack)
        {
            float logEndX = x + facing * 61;
            float logEndY = y + (handY + 17) * scale;
            drawLine(x + facing * 30, y + handY * scale, logEndX, logEndY,
                 13 * scale, characterColor({.39f, .22f, .10f}, unit, gray));
            drawLine(x + facing * 35, y + (handY + 4) * scale, x + facing * 57,
                 y + (handY + 16) * scale, 2 * scale, characterColor({.61f, .36f, .16f}, unit, gray));
            drawEllipse(logEndX, logEndY, 4 * scale, 6 * scale,
                    characterColor({.78f, .55f, .30f}, unit, gray), 12);
            drawEllipse(logEndX, logEndY, 2 * scale, 3 * scale,
                    characterColor({.55f, .32f, .14f}, unit, gray), 10);
        }
        else if (unit.kind == Kind::Kate)
        {
            drawTriangle(x + facing * 34, y + (handY + 4) * scale, x + facing * 49,
                y + (handY + 7) * scale, x + facing * 34, y + (handY + 9) * scale,
                characterColor({.80f, .86f, .85f}, unit, gray));
        }
        else if (unit.kind == Kind::Sawyer)
        {
            if (showShield)
            {
                drawTriangle(x + facing * 27, y + 6 * scale, x + facing * 44,
                    y + 14 * scale, x + facing * 47, y + 96 * scale,
                    characterColor({.65f, .71f, .71f}, unit, gray));
                drawTriangle(x + facing * 27, y + 6 * scale, x + facing * 47,
                    y + 96 * scale, x + facing * 29, y + 84 * scale,
                    characterColor({.81f, .84f, .80f}, unit, gray));
                for (int i = 0; i < 5; i++)
                    drawEllipse(x + facing * 36, y + (20 + i * 13.0f) * scale, 1.5f * scale,
                            1.5f * scale, ink, 6);
                drawLine(x + facing * 30, y + 33 * scale, x + facing * 43,
                     y + 37 * scale, 2 * scale, ink);
            }
        }
        else if (unit.kind == Kind::Widmore)
        {
            drawLine(x + facing * 33, y + (handY + 2) * scale, x + facing * 40,
                 y + (handY + 19) * scale, 5 * scale, ink);
            drawLine(x + facing * 37, y + (handY + 18) * scale, x + facing * 54,
                 y + (handY + 23) * scale, 6 * scale, ink);
        }
        else
            drawEllipse(x + facing * 36, y + (handY + 5) * scale, 6 * scale, 5 * scale,
                    characterColor({.43f, .45f, .40f}, unit, gray), 7);
    }
    if (health)
    {
        Color barColor{.88f, .28f, .21f};
        if (friendly(unit.kind))
            barColor = {.29f, .79f, .35f};
        float hy = feet + 125 * scale;
        drawRectangle(x - 28 * scale, hy, 56 * scale, 9 * scale, ink);
        drawRectangle(x - 26 * scale, hy + 2 * scale, 52 * scale * std::max(0, unit.healthPoints) / maxHealth(unit.kind), 5 * scale,
             barColor);
        drawText(std::to_string(std::max(0, unit.healthPoints)) + "/" + std::to_string(maxHealth(unit.kind)), x - 13 * scale,
             hy + 13 * scale, std::max(1.0f, 1.1f * scale), white);
    }
}
