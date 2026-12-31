#pragma once

enum class Sound { Select, Place, Beer, Hit, Music, Screams, Crash, Cry, Beach, Jungle, Smoke, Win, Loss, Shot, Throw, Count };
void initAudio();
void closeAudio();
void playSound(Sound sound);
void updateAudio();
void drawSoundSettings();

constexpr float retreatShotTimes[] = {18.08f, 18.52f, 18.96f};
constexpr float retreatThrowTimes[] = {18.28f, 18.74f, 19.20f};
