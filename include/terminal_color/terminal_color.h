#pragma once

namespace terminal_color
{

enum class ColorCapability
{
    NoColor,
    Color16,
};

ColorCapability get_terminal_color_capabilites();
bool terminal_supports_color(ColorCapability capability);

enum class TerminalColor
{
    Black,
    Red,
    Green,
    Yellow,
    Blue,
    Magenta,
    Cyan,
    White,
    BrightBlack,
    BrightRed,
    BrightGreen,
    BrightYellow,
    BrightBlue,
    BrightMagenta,
    BrightCyan,
    BrightWhite,
};

void reset_terminal_colors();
void reset_terminal_foreground_color();
void set_terminal_foreground_color16(TerminalColor color);

}