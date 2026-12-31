#include "game.h"
#include <algorithm>
#include <cmath>

#include "stb_easy_font.h"

const Color white{.96f, .95f, .87f}, ink{.06f, .12f, .13f}, sand{.81f, .70f, .46f};
std::vector<Vertex> vertices;

void drawTriangle(float ax, float ay, float bx, float by, float cx, float cy, Color color)
{
    vertices.push_back({ax, ay, 0, color.r, color.g, color.b});
    vertices.push_back({bx, by, 0, color.r, color.g, color.b});
    vertices.push_back({cx, cy, 0, color.r, color.g, color.b});
}
void drawRectangle(float x, float y, float w, float h, Color color)
{
    drawTriangle(x, y, x + w, y, x + w, y + h, color);
    drawTriangle(x, y, x + w, y + h, x, y + h, color);
}
void drawEllipse(float x, float y, float radiusX, float radiusY, Color color, int sides)
{
    for (int i = 0; i < sides; i++)
    {
        float a = i * 2 * PI / sides, b = (i + 1) * 2 * PI / sides;
        drawTriangle(x, y, x + std::cos(a) * radiusX, y + std::sin(a) * radiusY, x + std::cos(b) * radiusX, y + std::sin(b) * radiusY, color);
    }
}
void drawLine(float ax, float ay, float bx, float by, float thickness, Color color)
{
    float dx = bx - ax, dy = by - ay, len = std::sqrt(dx * dx + dy * dy);
    if (len < .001f)
        return;
    float nx = -dy / len * thickness / 2, ny = dx / len * thickness / 2;
    drawTriangle(ax + nx, ay + ny, ax - nx, ay - ny, bx - nx, by - ny, color);
    drawTriangle(ax + nx, ay + ny, bx - nx, by - ny, bx + nx, by + ny, color);
}

void drawText(const std::string &label, float x, float y, float size, Color color)
{
    std::string fontText = label;
    float points[8192];
    int quads = stb_easy_font_print(0, 0, &fontText[0], nullptr, points, sizeof(points));
    float scale = size * .8f;
    for (int i = 0; i < quads; i++)
    {
        int start = i * 16;
        float left = x + points[start] * scale;
        float top = y + (10 - points[start + 1]) * scale;
        float right = x + points[start + 8] * scale;
        float bottom = y + (10 - points[start + 9]) * scale;
        drawRectangle(left, bottom, right - left, top - bottom, color);
    }
}

void drawCenteredText(const std::string &label, float y, float size, Color color)
{
    float width = textWidth(label, size);
    drawText(label, (WORLD_W - width) / 2, y, size, color);
}

bool mouseInside(float x, float y, float w, float h)
{
    return mouseX >= x && mouseX <= x + w && mouseY >= y && mouseY <= y + h;
}
float textWidth(const std::string &label, float size)
{
    std::string fontText = label;
    return stb_easy_font_width(&fontText[0]) * size * .8f;
}
