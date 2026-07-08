#pragma once

#include "raylib.h"
#include <cstdint>
#include <string_view>

constexpr Color HexColor(uint32_t hex)
{
    if (hex <= 0xFFFFFF)
    {
        return Color{
            static_cast<unsigned char>((hex >> 16) & 0xFF),
            static_cast<unsigned char>((hex >> 8) & 0xFF),
            static_cast<unsigned char>(hex & 0xFF),
            255
        };
    }

    return Color{
        static_cast<unsigned char>((hex >> 24) & 0xFF),
        static_cast<unsigned char>((hex >> 16) & 0xFF),
        static_cast<unsigned char>((hex >> 8) & 0xFF),
        static_cast<unsigned char>(hex & 0xFF)
    };
}

constexpr Color HexColor(unsigned char r, unsigned char g, unsigned char b, unsigned char a = 255)
{
    return Color{ r, g, b, a };
}

inline Color HexColor(std::string_view text)
{
    if (!text.empty() && text.front() == '#')
        text.remove_prefix(1);

    if (text.length() != 6 && text.length() != 8)
        return MAGENTA;    

    uint32_t value = 0;

    for (char c : text)
    {
        value <<= 4;

        if (c >= '0' && c <= '9')
            value |= c - '0';
        else if (c >= 'A' && c <= 'F')
            value |= c - 'A' + 10;
        else if (c >= 'a' && c <= 'f')
            value |= c - 'a' + 10;
        else
            return MAGENTA;    
    }

    if (text.length() == 6)
    {
        return Color{
            static_cast<unsigned char>((value >> 16) & 0xFF),
            static_cast<unsigned char>((value >> 8) & 0xFF),
            static_cast<unsigned char>(value & 0xFF),
            255
        };
    }

    return Color{
        static_cast<unsigned char>((value >> 24) & 0xFF),
        static_cast<unsigned char>((value >> 16) & 0xFF),
        static_cast<unsigned char>((value >> 8) & 0xFF),
        static_cast<unsigned char>(value & 0xFF)
    };
}