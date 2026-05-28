#include <format>
#include <string>
#include <terminal_color/terminal_color.h>
#include <curses.h>
#include <term.h>

namespace terminal_color
{

static bool initialize_terminal_capabilties()
{
    static bool initialized = false;
    if (initialized)
    {
        return true;
    }

    static const int STDOUT_FD = 1;

    int error_code;
    return setupterm(nullptr, STDOUT_FD, &error_code) == OK;
}

ColorCapability get_terminal_color_capabilites()
{
    if (!initialize_terminal_capabilties())
    {
        return ColorCapability::NoColor;
    }

    const int num_colors = tigetnum("colors");
    if (num_colors >= 16)
    {
        return ColorCapability::Color16;
    }
    else
    {
        return ColorCapability::NoColor;
    }
}

bool terminal_supports_color(ColorCapability capability)
{
    ColorCapability actual_capability = get_terminal_color_capabilites();
    if (capability == ColorCapability::Color16) {
        return actual_capability == ColorCapability::Color16;
    } else {
        return true;
    }
}

static int terminal_color_to_foreground_color_code(TerminalColor color)
{
    using enum terminal_color::TerminalColor;
    
    switch (color)
    {
        case Black: return 30;
        case Red: return 31;
        case Green: return 32;
        case Yellow: return 33;
        case Blue: return 34;
        case Magenta: return 35;
        case Cyan: return 36;
        case White: return 37;
        case BrightBlack: return 90;
        case BrightRed: return 91;
        case BrightGreen: return 92;
        case BrightYellow: return 93;
        case BrightBlue: return 94;
        case BrightMagenta: return 95;
        case BrightCyan: return 96;
        case BrightWhite: return 97;
    }
}

void reset_terminal_colors()
{
    reset_terminal_foreground_color();
}

void reset_terminal_foreground_color()
{
    const char ctrl[] = "\033[39m";
    std::fwrite(ctrl, 1, sizeof(ctrl), stdout);
}

void set_terminal_foreground_color16(TerminalColor color)
{
    const std::string ctrl = std::format("\033[{}m", terminal_color_to_foreground_color_code(color));
    std::fwrite(ctrl.data(), 1, ctrl.size(), stdout);
}

}