#define NOMINMAX
#define MINIAUDIO_IMPLEMENTATION
#include "miniaudio.h"
#include "audio.h"
#include "game.h"
#include <filesystem>
#include <iostream>

static ma_engine engine;
static bool audioReady;
static int volume = 60;
static bool muted;
static const int soundCount = static_cast<int>(Sound::Count);
static ma_sound soundClips[soundCount];
static bool soundLoaded[soundCount];

void initAudio()
{
    std::error_code ec;
    std::filesystem::path folder = std::filesystem::current_path(ec) / "assets" / "audio";
    if (!std::filesystem::exists(folder, ec))
        folder = std::filesystem::current_path(ec).parent_path() / "assets" / "audio";
#ifdef LOST_SOURCE_DIR
    if (!std::filesystem::exists(folder, ec))
        folder = std::filesystem::path(LOST_SOURCE_DIR) / "assets" / "audio";
#endif
    bool hasAudio = false;
    if (std::filesystem::is_directory(folder, ec))
        for (const auto &entry : std::filesystem::directory_iterator(folder, ec))
        {
            const auto ext = entry.path().extension();
            if (ext == ".wav" || ext == ".mp3" || ext == ".flac")
                hasAudio = true;
        }
    if (!hasAudio)
    {
        std::cerr << "Optional audio assets not found; playing silently.\n";
        return;
    }
    if (ma_engine_init(nullptr, &engine) != MA_SUCCESS)
    {
        std::cerr << "Audio unavailable; playing silently.\n";
        return;
    }
    audioReady = true;
    ma_engine_set_volume(&engine, volume / 100.0f);

    const char *soundFileNames[] = {"select.wav", "place.wav", "beer.wav", "hit.wav",
                              "lost-score.flac", "screams.wav", "crash.wav", "cry.wav", "beach.wav", "jungle.wav", "smoke.wav", "win.wav", "loss.wav", "shot.mp3", "throw.wav"};
    const float soundVolumes[] = {.55f, .50f, .75f, .65f, .40f, .55f, .95f, .38f, .45f, .35f, .75f, .80f, .65f, .70f, .52f};
    for (int i = 0; i < soundCount; i++)
    {
        std::filesystem::path path = folder / soundFileNames[i];
#ifdef _WIN32
        const auto loaded = ma_sound_init_from_file_w(&engine, path.c_str(), 0, nullptr, nullptr, &soundClips[i]);
#else
        const auto loaded = ma_sound_init_from_file(&engine, path.c_str(), 0, nullptr, nullptr, &soundClips[i]);
#endif
        if (loaded != MA_SUCCESS)
            continue;
        soundLoaded[i] = true;
        ma_sound_set_volume(&soundClips[i], soundVolumes[i]);
        if (i == static_cast<int>(Sound::Music) || i == static_cast<int>(Sound::Beach)
            || i == static_cast<int>(Sound::Jungle))
            ma_sound_set_looping(&soundClips[i], MA_TRUE);
    }
}

void closeAudio()
{
    for (int i = 0; i < soundCount; i++)
        if (soundLoaded[i])
            ma_sound_uninit(&soundClips[i]);
    if (audioReady)
        ma_engine_uninit(&engine);
}

void playSound(Sound sound)
{
    int i = static_cast<int>(sound);
    if (!soundLoaded[i])
        return;
    ma_sound_seek_to_pcm_frame(&soundClips[i], 0);
    ma_sound_start(&soundClips[i]);
}

static void stopSound(Sound sound)
{
    int i = static_cast<int>(sound);
    if (soundLoaded[i])
        ma_sound_stop(&soundClips[i]);
}

void updateAudio()
{
    static bool inCutscene = false;
    static bool musicPlaying = false;
    static float previousCutsceneTime = -1;
    bool cutscene = screen == Screen::Cutscene;
    static Screen previousScreen = Screen::Menu;
    bool result = screen == Screen::Won || screen == Screen::Lost;
    bool wantsMusic = !cutscene && !result;
    if (!wantsMusic && musicPlaying)
        stopSound(Sound::Music);
    if (wantsMusic && !musicPlaying)
        playSound(Sound::Music);
    musicPlaying = wantsMusic;

    if (screen != previousScreen)
    {
        if (previousScreen == Screen::Won)
            stopSound(Sound::Win);
        if (previousScreen == Screen::Lost)
            stopSound(Sound::Loss);
        if (screen == Screen::Won)
            playSound(Sound::Win);
        if (screen == Screen::Lost)
            playSound(Sound::Loss);
        previousScreen = screen;
    }

    if (cutscene)
    {
        if (previousCutsceneTime < 1.3f && cutsceneTime >= 1.3f)
            playSound(Sound::Screams);
        if (previousCutsceneTime < 3.4f && cutsceneTime >= 3.4f)
        {
            stopSound(Sound::Screams);
            playSound(Sound::Crash);
        }
        if (previousCutsceneTime < 3.8f && cutsceneTime >= 3.8f)
        {
            playSound(Sound::Cry);
            playSound(Sound::Beach);
        }
        if (previousCutsceneTime < 4.6f && cutsceneTime >= 4.6f)
            stopSound(Sound::Cry);
        if (previousCutsceneTime < 9 && cutsceneTime >= 9)
        {
            stopSound(Sound::Beach);
            playSound(Sound::Jungle);
        }
        if (previousCutsceneTime < 10.1f && cutsceneTime >= 10.1f)
            playSound(Sound::Smoke);
        for (int shotIndex = 0; shotIndex < 3; shotIndex++)
        {
            float cueTime = retreatShotTimes[shotIndex];
            if (previousCutsceneTime < cueTime && cutsceneTime >= cueTime)
                playSound(Sound::Shot);
        }
        for (int throwIndex = 0; throwIndex < 3; throwIndex++)
        {
            float cueTime = retreatThrowTimes[throwIndex];
            if (previousCutsceneTime < cueTime && cutsceneTime >= cueTime)
                playSound(Sound::Throw);
        }
        previousCutsceneTime = cutsceneTime;
    }
    else if (inCutscene)
    {
        stopSound(Sound::Screams);
        stopSound(Sound::Crash);
        stopSound(Sound::Cry);
        stopSound(Sound::Beach);
        stopSound(Sound::Jungle);
        stopSound(Sound::Smoke);
        stopSound(Sound::Shot);
        stopSound(Sound::Throw);
        previousCutsceneTime = -1;
    }
    inCutscene = cutscene;
}

void drawSoundSettings()
{
    drawEnvironment(false);
    drawRectangle(280, 109, 720, 489, ink);
    drawCenteredText("SOUND SETTINGS", 485, 5);
    drawCenteredText("VOLUME " + std::to_string(volume) + "%", 417, 3);
    if (drawButton("VOLUME UP", 460, 335, 360, 48) && volume < 100)
        volume += 10;
    if (drawButton("VOLUME DOWN", 460, 275, 360, 48) && volume > 0)
        volume -= 10;
    std::string muteLabel = "MUTE ALL SOUND";
    if (muted)
        muteLabel = "UNMUTE SOUND";
    if (drawButton(muteLabel, 460, 215, 360, 48))
        muted = !muted;
    if (drawButton("BACK", 460, 155, 360, 48))
        screen = Screen::Menu;

    if (audioReady)
    {
        float gain = volume / 100.0f;
        if (muted)
            gain = 0;
        ma_engine_set_volume(&engine, gain);
    }
}
