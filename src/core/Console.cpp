#include "Console.hpp"

#include <iostream>

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

namespace {
bool g_color = true;
bool g_clear = true;
bool g_interactive = true;
} // namespace

void Console::init() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    HANDLE output = GetStdHandle(STD_OUTPUT_HANDLE);
    if (output != INVALID_HANDLE_VALUE) {
        DWORD mode = 0;
        if (GetConsoleMode(output, &mode) != 0) {
            SetConsoleMode(output, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
        }
    }
#endif
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
}

void Console::shutdown() {
    std::cout.flush();
}

void Console::clear() {
    if (!g_clear) {
        return;
    }
#ifdef _WIN32
    if (g_color) {
        std::cout << "\033[2J\033[H";
    } else {
        std::system("cls");
    }
#else
    std::cout << "\033[2J\033[H";
#endif
}

void Console::setColorEnabled(bool enabled) {
    g_color = enabled;
}

bool Console::colorEnabled() {
    return g_color;
}

void Console::setClearEnabled(bool enabled) {
    g_clear = enabled;
}

void Console::setInteractive(bool interactive) {
    g_interactive = interactive;
}

bool Console::interactive() {
    return g_interactive;
}

std::string Console::readLine(const std::string& prompt) {
    std::cout << prompt;
    std::cout.flush();
    std::string line;
    if (!std::getline(std::cin, line)) {
        return "";
    }
    return line;
}

void Console::waitEnter(const std::string& prompt) {
    std::cout << prompt;
    std::cout.flush();
    std::string line;
    std::getline(std::cin, line);
}

std::string Console::color(const std::string& text, const std::string& code) {
    if (!g_color || code.empty()) {
        return text;
    }
    return "\033[" + code + "m" + text + "\033[0m";
}

int Console::width() {
#ifdef _WIN32
    CONSOLE_SCREEN_BUFFER_INFO info;
    if (GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &info) != 0) {
        int width = static_cast<int>(info.srWindow.Right - info.srWindow.Left + 1);
        if (width >= 60) {
            return width;
        }
    }
#endif
    return 120;
}

bool Console::eof() {
    return std::cin.eof();
}
