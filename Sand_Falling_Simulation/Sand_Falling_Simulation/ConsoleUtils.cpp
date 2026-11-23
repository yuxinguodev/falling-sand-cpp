/***********************************************************************
Bachelor of Software Engineering
Media Design School at Strayer
Auckland
New Zealand
(c) 2026 Media Design School at Strayer
File Name : ConsoleUtils.cpp
Description : Provides console clearing, cursor positioning, colour, and display utilities.
Author : Yuxin Guo
Mail : yuxin.guo1@mds.ac.nz
**************************************************************************/

#include "ConsoleUtils.h"

#include <iostream>
#include <windows.h>

// Clear the console
void clearScreen()
{
    HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);

    CONSOLE_SCREEN_BUFFER_INFO info{};

    if (!GetConsoleScreenBufferInfo(console, &info))
        return;

    DWORD cells = static_cast<DWORD>(info.dwSize.X)
        * static_cast<DWORD>(info.dwSize.Y);

    DWORD written = 0;
    COORD origin{ 0, 0 };

    FillConsoleOutputCharacterA(
        console, ' ', cells, origin, &written
    );

    FillConsoleOutputAttribute(
        console, info.wAttributes,
        cells, origin, &written
    );

    SetConsoleCursorPosition(console, origin);
}

// Move cursor
void gotoXY(int x, int y)
{
    COORD position{
        static_cast<SHORT>(x),
        static_cast<SHORT>(y)
    };

    SetConsoleCursorPosition(
        GetStdHandle(STD_OUTPUT_HANDLE),
        position
    );
}

// Set console colour
void setRgb(EColour colour)
{
    constexpr WORD R = FOREGROUND_RED;
    constexpr WORD G = FOREGROUND_GREEN;
    constexpr WORD B = FOREGROUND_BLUE;
    constexpr WORD I = FOREGROUND_INTENSITY;

    constexpr WORD WHITE_BG =
        BACKGROUND_RED |
        BACKGROUND_GREEN |
        BACKGROUND_BLUE |
        BACKGROUND_INTENSITY;

    static constexpr WORD palette[16] =
    {
        I | R | G | B,        // White on Black
        I | R,                // Red on Black
        I | G,                // Green on Black
        I | R | G,            // Yellow on Black
        I | B,                // Blue on Black
        I | R | B,            // Magenta on Black
        I | G | B,            // Cyan on Black
        BACKGROUND_INTENSITY, // Black on Gray
        WHITE_BG,             // Black on White
        WHITE_BG | I | R,
        WHITE_BG | I | G,
        WHITE_BG | I | R | G,
        WHITE_BG | I | B,
        WHITE_BG | I | R | B,
        WHITE_BG | I | G | B,
        WHITE_BG | I | R | G | B
    };

    int index = static_cast<int>(colour);

    if (index < 0 || index >= 16)
        return;

    SetConsoleTextAttribute(
        GetStdHandle(STD_OUTPUT_HANDLE),
        palette[index]
    );
}

// Change console font size
void fontSize(int width, int height)
{
    if (width <= 0 || height <= 0)
        return;

    HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);

    CONSOLE_FONT_INFOEX font{};
    font.cbSize = sizeof(CONSOLE_FONT_INFOEX);

    if (GetCurrentConsoleFontEx(console, FALSE, &font))
    {
        font.dwFontSize.X = static_cast<SHORT>(width);
        font.dwFontSize.Y = static_cast<SHORT>(height);

        SetCurrentConsoleFontEx(console, FALSE, &font);
    }
}

// Draw a border (additional helper)
void drawBorder(int width, int height, int R, int G, int B)
{
    if (width < 2 || height < 2)
        return;

    setRgb(R, G, B);

    // Top and bottom
    for (int x = 0; x < width; ++x)
    {
        gotoXY(x, 0);
        std::cout << '-';

        gotoXY(x, height - 1);
        std::cout << '-';
    }

    // Left and right
    for (int y = 1; y < height - 1; ++y)
    {
        gotoXY(0, y);
        std::cout << '|';

        gotoXY(width - 1, y);
        std::cout << '|';
    }
    std::cout << '\n';
}



// Enable ANSI RGB colour support
bool enableRgb()
{
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;

    if (hConsole == INVALID_HANDLE_VALUE ||
        !GetConsoleMode(hConsole, &mode))
    {
        return false;
    }

    return SetConsoleMode(
        hConsole,
        mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING
    ) != 0;
}

// Set RGB text colour
void setRgb(int red, int green, int blue)
{
    // Automatically enable RGB on first use
    static const bool rgbEnabled = enableRgb();

    if (!rgbEnabled)
    {
        static bool errorReported = false;

        if (!errorReported)
        {
            std::cerr << "Failed to enable RGB colours.\n";
            errorReported = true;
        }

        return;
    }

    // Clamp RGB values to 0-255
    if (red < 0) red = 0;
    if (red > 255) red = 255;

    if (green < 0) green = 0;
    if (green > 255) green = 255;

    if (blue < 0) blue = 0;
    if (blue > 255) blue = 255;

    // ANSI 24-bit RGB
    std::cout << "\x1b[38;2;"
        << red << ";"
        << green << ";"
        << blue << "m";
}

// Reset console colours
void reSetRgb()
{
    std::cout << "\x1b[0m";
}


ConsoleSize getConsoleSize()
{
    ConsoleSize size;

    HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_SCREEN_BUFFER_INFO info{};

    if (!GetConsoleScreenBufferInfo(console, &info))
    {
        return size;
    }

    size.width =
        info.srWindow.Right - info.srWindow.Left + 1;

    size.height =
        info.srWindow.Bottom - info.srWindow.Top + 1;

    size.left = info.srWindow.Left;
    size.top = info.srWindow.Top;
    size.valid = true;

    return size;
}