#include "PauseUI.hpp"
#include "HexButton.hpp"

PauseAction PauseUI::Update() const
{
    if (IsKeyPressed(KEY_ESCAPE))
        return PauseAction::Resume;

    if (!IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        return PauseAction::None;

    const Vector2 mouse = GetMousePosition();
    if (CheckHexButton(ButtonBounds(0), mouse)) return PauseAction::Resume;
    if (CheckHexButton(ButtonBounds(1), mouse)) return PauseAction::Restart;
    if (CheckHexButton(ButtonBounds(2), mouse)) return PauseAction::Home;
    return PauseAction::None;
}

void PauseUI::Draw(std::uint32_t seed) const
{
    DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Fade(BLACK, 0.68f));
    const Rectangle panel{
        GetScreenWidth() * 0.5f - 155.0f,
        GetScreenHeight() * 0.5f - 190.0f,
        310.0f,
        380.0f};
    DrawRectangleRounded(panel, 0.12f, 8, Color{17, 38, 32, 248});
    DrawRectangleRoundedLinesEx(panel, 0.12f, 8, 2.0f, Color{112, 156, 112, 255});

    const char* title = "PAUSED";
    DrawText(title, GetScreenWidth() / 2 - MeasureText(title, 38) / 2,
             static_cast<int>(panel.y + 38.0f), 38, Color{220, 239, 185, 255});
    const char* seedText = TextFormat("SEED  %u", seed);
    DrawText(seedText, GetScreenWidth() / 2 - MeasureText(seedText, 18) / 2,
             static_cast<int>(panel.y + 88.0f), 18, Color{151, 207, 196, 255});

    const char* labels[]{"RESUME", "RESTART", "HOME"};
    for (int i = 0; i < 3; ++i)
    {
        const Rectangle bounds = ButtonBounds(i);
        DrawButton(bounds, labels[i], CheckHexButton(bounds, GetMousePosition()));
    }
}

Rectangle PauseUI::ButtonBounds(int index) const
{
    return {
        GetScreenWidth() * 0.5f - 105.0f,
        GetScreenHeight() * 0.5f - 80.0f + index * 78.0f,
        210.0f,
        56.0f};
}

void PauseUI::DrawButton(Rectangle bounds, const char* text, bool hovered) const
{
    DrawHexButton(bounds,
        hovered ? Color{103, 154, 88, 255} : Color{42, 74, 58, 255},
        hovered ? Color{236, 225, 139, 255} : Color{102, 137, 105, 255},
        hovered ? 4.0f : 3.0f);
    const int fontSize = 22;
    DrawText(text,
        static_cast<int>(bounds.x + (bounds.width - MeasureText(text, fontSize)) * 0.5f),
        static_cast<int>(bounds.y + (bounds.height - fontSize) * 0.5f),
        fontSize, RAYWHITE);
}
