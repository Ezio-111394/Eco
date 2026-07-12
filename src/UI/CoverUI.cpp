#include "CoverUI.hpp"
#include "HexButton.hpp"

#include <cmath>

namespace
{
Rectangle StartButton()
{
    return {GetScreenWidth() * 0.5f - 110.0f, 500.0f, 220.0f, 58.0f};
}

Rectangle CreditsButton()
{
    return {GetScreenWidth() * 0.5f - 110.0f, 572.0f, 220.0f, 50.0f};
}

Rectangle SeedInput()
{
    return {GetScreenWidth() * 0.5f - 110.0f, 438.0f, 220.0f, 44.0f};
}

Rectangle BackButton()
{
    return {GetScreenWidth() * 0.5f - 90.0f, 570.0f, 180.0f, 50.0f};
}
}

CoverAction CoverUI::Update(bool showingCredits)
{
    if (showingCredits && IsKeyPressed(KEY_ESCAPE))
        return CoverAction::Back;

    if (!showingCredits && seedFocused)
    {
        for (int character = GetCharPressed(); character > 0; character = GetCharPressed())
        {
            if (character >= '0' && character <= '9' && seedText.size() < 10)
                seedText.push_back(static_cast<char>(character));
        }

        if (IsKeyPressed(KEY_BACKSPACE) && !seedText.empty())
            seedText.pop_back();
    }

    if (!IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        return CoverAction::None;

    const Vector2 mouse = GetMousePosition();
    if (showingCredits)
        return CheckHexButton(BackButton(), mouse)
            ? CoverAction::Back : CoverAction::None;

    if (CheckHexButton(SeedInput(), mouse))
    {
        seedFocused = true;
        return CoverAction::None;
    }

    seedFocused = false;
    if (CheckHexButton(StartButton(), mouse))
        return CoverAction::Start;
    if (CheckHexButton(CreditsButton(), mouse))
        return CoverAction::Credits;
    return CoverAction::None;
}

void CoverUI::Draw(bool showingCredits, CoverTerrainTiles terrainTiles) const
{
    DrawRectangleGradientV(0, 0, GetScreenWidth(), GetScreenHeight(),
        Color{143, 205, 143, 255}, Color{66, 145, 99, 255});

    if (showingCredits)
    {
        DrawText("CREDITS", GetScreenWidth() / 2 - MeasureText("CREDITS", 42) / 2,
                 155, 42, Color{22, 67, 50, 255});
        DrawText("Eco", GetScreenWidth() / 2 - MeasureText("Eco", 28) / 2,
                 260, 28, RAYWHITE);
        DrawText("Built with raylib", GetScreenWidth() / 2 - MeasureText("Built with raylib", 20) / 2,
                 310, 20, Color{31, 91, 65, 255});

        DrawText("Coding by Ezio422", GetScreenWidth() / 2 - MeasureText("Coding by Ezio422", 20) / 2,
                 360, 20, Color{31, 91, 65, 255});

        DrawText("Publishing by Dfasole83", GetScreenWidth() / 2 - MeasureText("Publishing by Dfasole83", 20) / 2,
                 390, 20, Color{31, 91, 65, 255});

        DrawText("Art by Kenney.nl", GetScreenWidth() / 2 - MeasureText("Art by Kenney.nl", 20) / 2,
                 420, 20, Color{31, 91, 65, 255});

        const Rectangle back = BackButton();
        DrawButton(back, "BACK", CheckHexButton(back, GetMousePosition()));
        return;
    }

    DrawLogo(terrainTiles);
    DrawText("BUILD A LIVING WORLD",
        GetScreenWidth() / 2 - MeasureText("BUILD A LIVING WORLD", 20) / 2,
        397, 20, Color{24, 77, 55, 255});

    const Rectangle seedInput = SeedInput();
    DrawText("SEED", static_cast<int>(seedInput.x), 419, 16,
        Color{24, 77, 55, 255});
    DrawHexButton(seedInput,
        seedFocused ? Color{236, 239, 201, 255} : Color{211, 226, 181, 255},
        seedFocused ? Color{236, 207, 91, 255} : Color{57, 104, 73, 255},
        seedFocused ? 4.0f : 3.0f);
    const char* displayedSeed = seedText.empty() ? "0" : seedText.c_str();
    DrawText(displayedSeed,
        static_cast<int>(seedInput.x + (seedInput.width - MeasureText(displayedSeed, 22)) * 0.5f),
        static_cast<int>(seedInput.y + 11.0f), 22, Color{24, 77, 55, 255});

    const Rectangle start = StartButton();
    const Rectangle credits = CreditsButton();
    DrawButton(start, "START", CheckHexButton(start, GetMousePosition()));
    DrawButton(credits, "CREDITS", CheckHexButton(credits, GetMousePosition()));
}

std::uint32_t CoverUI::GetSeed() const
{
    std::uint64_t value = 0;
    for (const char digit : seedText)
    {
        if (digit < '0' || digit > '9')
            continue;
        value = value * 10u + static_cast<unsigned>(digit - '0');
        if (value > 0xffffffffull)
            return 0xffffffffu;
    }
    return static_cast<std::uint32_t>(value);
}

void CoverUI::DrawLogo(CoverTerrainTiles terrainTiles) const
{
    static constexpr Vector2 eVertical[]{
        {105.0f, 150.0f}, {73.0f, 205.0f}, {42.0f, 260.0f},
        {73.0f, 315.0f}, {105.0f, 370.0f}};
    static constexpr Vector2 eTop[]{
        {105.0f, 150.0f}, {162.0f, 150.0f}, {220.0f, 150.0f}};
    static constexpr Vector2 eMiddle[]{
        {42.0f, 260.0f}, {112.0f, 260.0f}, {188.0f, 260.0f}};
    static constexpr Vector2 eBottom[]{
        {105.0f, 370.0f}, {162.0f, 370.0f}, {220.0f, 370.0f}};

    static constexpr Vector2 cOutline[]{
        {460.0f, 150.0f}, {352.0f, 150.0f}, {292.0f, 260.0f},
        {352.0f, 370.0f}, {460.0f, 370.0f}};

    static constexpr Vector2 oOutline[]{
        {570.0f, 150.0f}, {640.0f, 150.0f}, {684.0f, 260.0f},
        {640.0f, 370.0f}, {570.0f, 370.0f}, {510.0f, 260.0f},
        {570.0f, 150.0f}};

    DrawHexPath(eVertical, static_cast<int>(sizeof(eVertical) / sizeof(eVertical[0])), terrainTiles.e);
    DrawHexPath(eTop, static_cast<int>(sizeof(eTop) / sizeof(eTop[0])), terrainTiles.e);
    DrawHexPath(eMiddle, static_cast<int>(sizeof(eMiddle) / sizeof(eMiddle[0])), terrainTiles.e);
    DrawHexPath(eBottom, static_cast<int>(sizeof(eBottom) / sizeof(eBottom[0])), terrainTiles.e);
    DrawHexPath(cOutline, static_cast<int>(sizeof(cOutline) / sizeof(cOutline[0])), terrainTiles.c);
    DrawHexPath(oOutline, static_cast<int>(sizeof(oOutline) / sizeof(oOutline[0])), terrainTiles.o);
}

void CoverUI::DrawHexPath(
    const Vector2* points,
    int count,
    const Texture2D* tile) const
{
    if (points == nullptr || count <= 0)
        return;

    constexpr float spacing = 34.0f;
    for (int segment = 1; segment < count; ++segment)
    {
        const Vector2 start = points[segment - 1];
        const Vector2 end = points[segment];
        const float dx = end.x - start.x;
        const float dy = end.y - start.y;
        const float distance = std::sqrt(dx * dx + dy * dy);
        const int steps = distance > 0.0f
            ? static_cast<int>(std::ceil(distance / spacing))
            : 1;

        for (int step = 0; step < steps; ++step)
        {
            const float t = static_cast<float>(step) / steps;
            const Vector2 center{start.x + dx * t, start.y + dy * t};
            DrawTerrainHex(center, tile);
        }
    }

    DrawTerrainHex(points[count - 1], tile);
}

void CoverUI::DrawTerrainHex(Vector2 center, const Texture2D* tile) const
{
    if (tile == nullptr || tile->id == 0)
    {
        DrawPoly(center, 6, 18.0f, 30.0f, Color{95, 160, 99, 255});
        return;
    }

    const Rectangle source{
        0.0f, 0.0f,
        static_cast<float>(tile->width),
        static_cast<float>(tile->height)};
    constexpr float width = 26.0f;
    constexpr float height = 30.0f;
    const Rectangle destination{center.x, center.y, width, height};
    DrawTexturePro(*tile, source, destination,
        {width * 0.5f, height * 0.5f}, 0.0f, WHITE);
}

void CoverUI::DrawButton(
    Rectangle bounds,
    const char* text,
    bool hovered) const
{
    DrawHexButton(bounds,
        hovered ? Color{112, 167, 91, 255} : Color{57, 104, 73, 255},
        hovered ? Color{236, 225, 139, 255} : Color{129, 166, 126, 255},
        hovered ? 4.0f : 3.0f);
    const int fontSize = 24;
    DrawText(text,
        static_cast<int>(bounds.x + (bounds.width - MeasureText(text, fontSize)) * 0.5f),
        static_cast<int>(bounds.y + (bounds.height - fontSize) * 0.5f),
        fontSize, RAYWHITE);
}
