#pragma once

#include "models.h"
#include <string>

// Interface for console operations
class IConsoleAdapter {
public:
    virtual ~IConsoleAdapter() = default;
    virtual void Initialize() = 0;
    virtual void Print(const std::string& text, ConsoleColor color = ConsoleColor::Reset) = 0;
    virtual int GetCursorX() = 0;
    virtual std::string ReadLine(const std::string& prompt) = 0;
};

// Cross-platform console adapter implementation
class ConsoleAdapter : public IConsoleAdapter {
public:
    ConsoleAdapter();
    ~ConsoleAdapter() override = default;

    void Initialize() override;
    void Print(const std::string& text, ConsoleColor color = ConsoleColor::Reset) override;
    int GetCursorX() override;
    std::string ReadLine(const std::string& prompt) override;

private:
    std::string GetColorCode(ConsoleColor color);
    
#ifdef _WIN32
    void* console_handle_{nullptr};
    void InitializeWindows();
#else
    void InitializeLinux();
#endif
};
