#include <atomic>
#include <chrono>
#include <csignal>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <print>
#include <terminal_color/terminal_color.h>

static void on_exit()
{
    terminal_color::reset_terminal_colors();
}

static std::atomic_bool interrupted = false;

static void on_interrupt(int)
{
    interrupted = true;
}

static void sleep_for_ms(std::uint32_t ms)
{
    using namespace std::chrono;
    
    auto start = steady_clock::now();
    while (steady_clock::now() - start < milliseconds(ms))
    {
        if (interrupted)
        {
            std::println();
            exit(0);
        }
    }
}

static void set_color(terminal_color::TerminalColor color)
{
    using namespace terminal_color;
    
    std::print("Setting terminal color... ");
    std::fflush(stdout);
        
    sleep_for_ms(500);
    
    set_terminal_foreground_color16(color);
    std::print("Done!");
}

int main()
{
    using namespace terminal_color;
    
    std::atexit(on_exit);
    std::signal(SIGINT, on_interrupt);
    
    set_color(TerminalColor::Red);
    
    std::fflush(stdout);
    sleep_for_ms(500);
    std::println();
    set_color(TerminalColor::Green);

    std::fflush(stdout);
    sleep_for_ms(500);
    std::println();
    set_color(TerminalColor::Blue);

    std::fflush(stdout);
    sleep_for_ms(500);
    std::println("\nExiting...");
    reset_terminal_colors();
}