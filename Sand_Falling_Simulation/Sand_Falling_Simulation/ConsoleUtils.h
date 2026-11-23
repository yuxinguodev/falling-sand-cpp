#pragma once

// Available console colour combinations
enum EColour
{
    COLOUR_WHITE_ON_BLACK = 0,
    COLOUR_RED_ON_BLACK = 1,
    COLOUR_GREEN_ON_BLACK = 2,
    COLOUR_YELLOW_ON_BLACK = 3,
    COLOUR_BLUE_ON_BLACK = 4,
    COLOUR_MAGENTA_ON_BLACK = 5,
    COLOUR_CYAN_ON_BLACK = 6,
    COLOUR_BLACK_ON_GRAY = 7,
    COLOUR_BLACK_ON_WHITE = 8,
    COLOUR_RED_ON_WHITE = 9,
    COLOUR_GREEN_ON_WHITE = 10,
    COLOUR_YELLOW_ON_WHITE = 11,
    COLOUR_BLUE_ON_WHITE = 12,
    COLOUR_MAGENTA_ON_WHITE = 13,
    COLOUR_CYAN_ON_WHITE = 14,
    COLOUR_WHITE_ON_WHITE = 15
};

// Clear the console screen
void clearScreen();

// Move the cursor to position (x, y)
void gotoXY(int x, int y);

// 16-colour palette
void setRgb(EColour colour);

// 24-bit RGB
bool enableRgb();
void setRgb(int red, int green, int blue);
void reSetRgb();

// Change console font size
void fontSize(int width, int height);

// Draw a rectangular console border
void drawBorder(int width, int height, int R, int G, int B);


// Console window information
struct ConsoleSize
{
    int width = 0;
    int height = 0;
    int left = 0;
    int top = 0;
    bool valid = false;
};

// Get current visible console size
ConsoleSize getConsoleSize();