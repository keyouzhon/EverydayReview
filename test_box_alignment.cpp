#include <iostream>
#include <string>
#include <windows.h>

int main() {
    // Set console to UTF-8
    SetConsoleOutputCP(65001);
    
    // Test box drawing
    std::cout << "Testing box alignment:\n\n";
    
    // 60 characters wide box
    std::cout << "╔════════════════════════════════════════════════════════════╗\n";
    std::cout << "║                                                            ║\n";
    std::cout << "║  Note Review System - Cross-Platform Edition              ║\n";
    std::cout << "║  Modular Architecture with FSRS Algorithm                 ║\n";
    std::cout << "║                                                            ║\n";
    std::cout << "╚════════════════════════════════════════════════════════════╝\n";
    
    std::cout << "\n";
    
    // Count characters
    std::string top = "╔════════════════════════════════════════════════════════════╗";
    std::string mid = "║                                                            ║";
    std::string bot = "╚════════════════════════════════════════════════════════════╝";
    
    std::cout << "Top line length: " << top.length() << " bytes\n";
    std::cout << "Mid line length: " << mid.length() << " bytes\n";
    std::cout << "Bot line length: " << bot.length() << " bytes\n";
    
    // Count spaces in middle
    int spaces = 0;
    for (char c : mid) {
        if (c == ' ') spaces++;
    }
    std::cout << "Spaces in middle: " << spaces << "\n";
    
    return 0;
}
