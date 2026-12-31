#include <GLFW/glfw3.h>
#include "game.h"
#include "audio.h"

bool drawButton(const std::string &label, float x, float y, float w, float h)
{
    bool hover = mouseInside(x, y, w, h);
    drawRectangle(x - 2, y - 2, w + 4, h + 4, {.58f, .57f, .37f});
    Color fill{.10f, .20f, .20f};
    if (hover)
        fill = {.30f, .42f, .31f};
    drawRectangle(x, y, w, h, fill);
    float size = 2;
    float width = textWidth(label, size);
    drawText(label, x + (w - width) / 2, y + (h - 14) / 2, size);
    return hover && mousePressed;
}
void drawMenu(GLFWwindow *window)
{
    drawEnvironment(false);
    drawRectangle(280, 109, 720, 489, ink);
    drawCenteredText("LOST", 477, 13);
    drawCenteredText("DEFEND THE CAMP", 427, 3);
    drawCenteredText("THE ISLAND IS NOT FINISHED WITH YOU", 384, 1.7f, {.74f, .75f, .58f});
    if (drawButton("START GAME", 460, 285, 360, 58))
        resetGame(true);
    if (drawButton("SOUND SETTINGS", 460, 225, 360, 44))
        screen = Screen::SoundSettings;
    if (drawButton("EXIT", 460, 165, 360, 44))
        glfwSetWindowShouldClose(window, true);
    drawCenteredText("JACK - KATE - SAWYER", 126, 2, {.74f, .75f, .58f});
}
void drawPauseOrResultMenu(float deltaTime)
{
    static Screen previousOverlay = Screen::Menu;
    static float jackEntranceProgress = 0;
    if (screen != previousOverlay)
        jackEntranceProgress = 0;
    previousOverlay = screen;
    if (jackEntranceProgress < 1)
        jackEntranceProgress += deltaTime * 2.8f;
    if (jackEntranceProgress > 1)
        jackEntranceProgress = 1;
    drawRectangle(315, 135, 650, 447, ink);
    std::string title = "CAMP LOST";
    std::string detail = "THE CAMP HAS BEEN OVERRUN";
    if (screen == Screen::Paused)
    {
        title = "PAUSED";
        detail = "THE ISLAND CAN WAIT";
    }
    else if (screen == Screen::Won)
    {
        title = "CAMP PROTECTED";
        detail = "ALL THREE WAVES DEFEATED";
    }
    drawCenteredText(title, 475, 4);
    drawCenteredText(detail, 430, 2);
    if (screen == Screen::Won || screen == Screen::Lost)
    {
        float slideProgress = 1 - (1 - jackEntranceProgress) * (1 - jackEntranceProgress);
        float x = 235 + 125 * slideProgress;
        float y = 297 + 55 * slideProgress;
        Color skin{.83f, .64f, .45f};
        Color hair{.17f, .12f, .08f};
        drawEllipse(x, y, 22, 28, skin, 14);
        drawEllipse(x - 6, y + 18, 20, 14, hair, 12);
        drawTriangle(x + 16, y + 6, x + 30, y - 4, x + 16, y - 8, skin);
        drawEllipse(x + 14, y + 4, 2.8f, 2.8f, ink, 8);
        drawLine(x + 2, y - 20, x + 16, y - 16, 6, hair);
        if (jackEntranceProgress >= .8f)
        {
            if (screen == Screen::Won)
                drawSpeechBubble(x + 17, y - 11, 75, {.60f, .94f, .85f}, "WE DID IT!");
            else
                drawSpeechBubble(x + 17, y - 11, 90, {.60f, .94f, .85f}, "WE TRY AGAIN. TOGETHER.");
        }
    }
    if (screen == Screen::Paused && drawButton("CONTINUE", 440, 365, 400, 53))
        screen = Screen::Playing;
    if (drawButton("RESTART GAME", 440, 285, 400, 53))
        resetGame(false);
    if (drawButton("MAIN MENU", 440, 205, 400, 53))
        screen = Screen::Menu;
}
