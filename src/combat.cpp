#include "game.h"
#include "audio.h"
#include <algorithm>
#include <cmath>

#include <random>

extern std::mt19937 enemyRandomizer;

void updateGame(float deltaTime)
{
    if (screen != Screen::Playing)
        return;
    gameTime += deltaTime;
    messageTimer = std::max(0.0f, messageTimer - deltaTime);
    spawnTimer -= deltaTime;
    if (enemiesSpawned < enemiesPerWave[waveIndex] && spawnTimer <= 0)
    {
        int lane = int(enemyRandomizer() % LANE_COUNT);
        int type = enemiesSpawned;
        if (enemiesSpawned > waveIndex)
            type = int(enemyRandomizer() % (waveIndex + 1));
        spawnUnit(Kind(int(Kind::Widmore) + type), lane, 1220);
        enemiesSpawned++;
        spawnTimer = 8.0f;
        if (waveIndex == 0)
            spawnTimer = 12.0f;
        else if (waveIndex == 1)
            spawnTimer = 10.0f;
    }
    
    std::vector<float> unitMovement(units.size(), 0);
    for (size_t i = 0; i < units.size(); i++)
    {
        Unit &unit = units[i];
        if (unit.healthPoints <= 0)
            continue;
        unit.attackCooldown -= deltaTime;
        if (unit.jumpTime >= 0)
        {
            unit.jumpTime += deltaTime;
            if (unit.jumpTime >= .85f)
                unit.jumpTime = -1;
        }
        float allowedMovement = movementSpeed(unit.kind) * deltaTime;
        for (size_t otherIndex = 0; otherIndex < units.size(); otherIndex++)
        {
            const Unit &other = units[otherIndex];
            if (other.healthPoints > 0 && other.lane == unit.lane && friendly(other.kind) != friendly(unit.kind))
            {
                float distance = other.x - unit.x;
                if (!friendly(unit.kind))
                    distance = -distance;
                if (distance >= -48 * GAME_SCALE)
                    allowedMovement = std::min(allowedMovement, std::max(0.0f, distance - 53 * GAME_SCALE) * .5f);
            }
        }
        unitMovement[i] = allowedMovement;
        if (!friendly(unit.kind))
            unitMovement[i] = -allowedMovement;
        unit.moving = allowedMovement > .01f;
    }
    for (size_t i = 0; i < units.size(); i++)
        units[i].x += unitMovement[i];
    for (size_t unitIndex = 0; unitIndex < units.size(); unitIndex++)
    {
        Unit &unit = units[unitIndex];
        if (unit.healthPoints <= 0 || unit.attackCooldown > 0 || unit.kind == Kind::Sawyer)
            continue;
        if (unit.kind == Kind::Kate || unit.kind == Kind::Widmore || unit.kind == Kind::Ben)
        {
            float shotX = unit.x - 25;
            if (friendly(unit.kind))
                shotX = unit.x + 25;
            projectiles.push_back({friendly(unit.kind), unit.lane, shotX, unit.kind == Kind::Widmore});

            unit.attackCooldown = 4.0f;
            if (unit.kind == Kind::Kate)
                unit.attackCooldown = 1.25f;
        }
        else
        {
            Unit *target = nullptr;
            float distance = 65 * GAME_SCALE;
            for (size_t otherIndex = 0; otherIndex < units.size(); otherIndex++)
            {
                Unit &other = units[otherIndex];
                if (other.healthPoints > 0 && other.lane == unit.lane && friendly(other.kind) != friendly(unit.kind))
                {
                    float targetDistance = std::abs(other.x - unit.x);
                    if (targetDistance < distance)
                    {
                        target = &other;
                        distance = targetDistance;
                    }
                }
            }
            if (target)
            {
                playSound(Sound::Hit);
                if (unit.kind == Kind::Smoke)
                {
                    target->healthPoints -= 2;
                    unit.attackCooldown = .95f;
                }
                else
                {
                    target->healthPoints--;
                    unit.attackCooldown = .85f;
                }
            }
        }
    }
    for (size_t projectileIndex = 0; projectileIndex < projectiles.size(); projectileIndex++)
    {
        Projectile &projectile = projectiles[projectileIndex];
        float previousX = projectile.x;
        if (projectile.friendly)
            projectile.x += 290 * deltaTime;
        else
            projectile.x -= 240 * deltaTime;
        Unit *target = nullptr;
        float closestContact = 100000;
        for (size_t unitIndex = 0; unitIndex < units.size(); unitIndex++)
        {
            Unit &unit = units[unitIndex];
            if (unit.healthPoints <= 0 || unit.lane != projectile.lane || friendly(unit.kind) == projectile.friendly)
                continue;
            float left = unit.x - 27 * GAME_SCALE;
            float right = unit.x + 27 * GAME_SCALE;
            if (unit.kind == Kind::Sawyer)
                right = unit.x + 47 * GAME_SCALE;
            if (right < std::min(previousX, projectile.x) || left > std::max(previousX, projectile.x))
                continue;
            if (!projectile.friendly && unit.kind != Kind::Sawyer)
            {
                if (projectile.high && unit.ducking)
                    continue;
                if (!projectile.high && jumpHeight(unit) > 23)
                    continue;
            }
            float distance = left;
            if (!projectile.friendly)
                distance = -right;
            if (distance < closestContact)
            {
                closestContact = distance;
                target = &unit;
            }
        }
        if (target)
        {
            target->healthPoints--;
            playSound(Sound::Hit);
            projectile.x = -9999;
        }
    }
   
    for (size_t i = 0; i < projectiles.size();)
    {
        if (projectiles[i].x < 0 || projectiles[i].x > WORLD_W)
            projectiles.erase(projectiles.begin() + i);
        else
            i++;
    }

    for (size_t i = 0; i < units.size();)
    {
        const Unit &unit = units[i];
        if (unit.healthPoints <= 0 || unit.x > 1300)
        {
            if (unit.healthPoints <= 0 && !friendly(unit.kind))
                beerPickups.push_back({unit.lane, unit.x});
            units.erase(units.begin() + i);
        }
        else
            i++;
    }

    for (size_t i = 0; i < beerPickups.size();)
    {
        bool collected = false;
        for (size_t unitIndex = 0; unitIndex < units.size(); unitIndex++)
        {
            const Unit &unit = units[unitIndex];
            if (friendly(unit.kind) && unit.lane == beerPickups[i].lane && std::abs(unit.x - beerPickups[i].x) < 33 * GAME_SCALE &&
                jumpHeight(unit) < 25)
            {
                collected = true;
                break;
            }
        }

        if (collected)
        {
            beerCount += 10;
            playSound(Sound::Beer);
            message = "DHARMA BEER COLLECTED +10";
            messageTimer = 2;
            beerPickups.erase(beerPickups.begin() + i);
        }
        else
            i++;
    }

    bool enemyRemains = false;
    for (size_t unitIndex = 0; unitIndex < units.size(); unitIndex++)
    {
        const Unit &unit = units[unitIndex];
        if (!friendly(unit.kind))
        {
            if (unit.x <= 142)
            {
                screen = Screen::Lost;
                return;
            }
            enemyRemains = true;
        }
    }
    if (enemiesSpawned == enemiesPerWave[waveIndex] && !enemyRemains)
    {
        if (waveIndex == 2)
        {
            screen = Screen::Won;
        }
        else
        {
            waveIndex++;
            enemiesSpawned = 0;
            spawnTimer = 3;
            message = "WAVE CLEARED - REINFORCEMENTS APPROACH";
            messageTimer = 3;
        }
    }
}
