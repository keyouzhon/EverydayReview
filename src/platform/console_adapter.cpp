#include "platform/console_adapter.h"
#include <iostream>
#include <locale>

#ifdef _WIN32
#include <windows.h>
#include <io.h>
#include <fcntl.h>
#else
#include <unistd.h>
#include <sys/ioctl.h>
#endif

ConsoleAdapter::ConsoleAdapter() {
    Initialize();
}

void ConsoleAdapter::Initialize() {
#ifdef _WIN32
    InitializeWindows();
#else
    InitializeLinux();
#endif
}

#ifdef _WIN32
void ConsoleAdapter::InitializeWindows() {
    // Set console input and output to UTF-8
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
    
    console_handle_ = GetStdHandle(STD_OUTPUT_HANDLE);
    
    if (console_handle_ != INVALID_HANDLE_VALUE) {
        DWORD mode = 0;
        if (GetConsoleMode(console_handle_, &mode)) {
            mode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
            SetConsoleMode(console_handle_, mode);
        }
    }
}
#else
void ConsoleAdapter::InitializeLinux() {
    // Linux terminals typically support UTF-8 and ANSI codes by default
}
#endif

std::string ConsoleAdapter::GetColorCode(ConsoleColor color) {
    switch (color) {
        case ConsoleColor::Reset:  return "\033[0m";
        case ConsoleColor::Bold:   return "\033[1m";
        case ConsoleColor::Red:    return "\033[31m";
        case ConsoleColor::Green:  return "\033[32m";
        case ConsoleColor::Yellow: return "\033[33m";
        case ConsoleColor::Blue:   return "\033[34m";
        case ConsoleColor::Cyan:   return "\033[36m";
        case ConsoleColor::White:  return "\033[37m";
        case ConsoleColor::Gray:   return "\033[90m";
        default: return "\033[0m";
    }
}

void ConsoleAdapter::Print(const std::string& text, ConsoleColor color) {
#ifdef _WIN32
    // On Windows, use WriteConsoleW for proper UTF-8 support
    if (console_handle_ != nullptr && console_handle_ != INVALID_HANDLE_VALUE) {
        std::string output;
        if (color != ConsoleColor::Reset) {
            output += GetColorCode(color);
        }
        output += text;
        if (color != ConsoleColor::Reset) {
            output += GetColorCode(ConsoleColor::Reset);
        }
        
        // Convert UTF-8 to UTF-16 for Windows console
        int wlen = MultiByteToWideChar(CP_UTF8, 0, output.c_str(), -1, nullptr, 0);
        if (wlen > 0) {
            std::wstring woutput(wlen, 0);
            MultiByteToWideChar(CP_UTF8, 0, output.c_str(), -1, &woutput[0], wlen);
            DWORD written;
            WriteConsoleW(static_cast<HANDLE>(console_handle_), woutput.c_str(), 
                         static_cast<DWORD>(woutput.length() - 1), &written, nullptr);
        }
    } else {
        // Fallback to cout
        if (color != ConsoleColor::Reset) {
            std::cout << GetColorCode(color);
        }
        std::cout << text;
        if (color != ConsoleColor::Reset) {
            std::cout << GetColorCode(ConsoleColor::Reset);
        }
        std::cout.flush();
    }
#else
    // On Linux, cout works fine with UTF-8
    if (color != ConsoleColor::Reset) {
        std::cout << GetColorCode(color);
    }
    std::cout << text;
    if (color != ConsoleColor::Reset) {
        std::cout << GetColorCode(ConsoleColor::Reset);
    }
    std::cout.flush();
#endif
}

int ConsoleAdapter::GetCursorX() {
#ifdef _WIN32
    if (console_handle_ != nullptr && console_handle_ != INVALID_HANDLE_VALUE) {
        CONSOLE_SCREEN_BUFFER_INFO csbi;
        if (GetConsoleScreenBufferInfo(static_cast<HANDLE>(console_handle_), &csbi)) {
            return csbi.dwCursorPosition.X;
        }
    }
    return 0;
#else
    // On Linux, cursor position is harder to get reliably
    // Return 0 as fallback
    return 0;
#endif
}

std::string ConsoleAdapter::ReadLine(const std::string& prompt) {
    if (!prompt.empty()) {
        std::cout << prompt;
        std::cout.flush();
    }
    
    std::string line;
    std::getline(std::cin, line);
    return line;
}
