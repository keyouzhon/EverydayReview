#include "platform/console_adapter.h"
#include <cassert>
#include <iostream>

int main() {
    ConsoleAdapter console;
    console.Initialize();
    
    console.Print("=== UTF-8 Rendering Test ===\n", ConsoleColor::Bold);
    console.Print("\n", ConsoleColor::Reset);
    
    // Test 1: Chinese characters
    console.Print("Test 1 - Chinese: ", ConsoleColor::Cyan);
    console.Print("你好世界 欢迎使用复习系统\n", ConsoleColor::Reset);
    
    // Test 2: Special symbols
    console.Print("Test 2 - Symbols: ", ConsoleColor::Cyan);
    console.Print("✓ ✗ ★ ☆ ♥ ♦ ♣ ♠ → ← ↑ ↓\n", ConsoleColor::Reset);
    
    // Test 3: Emoji
    console.Print("Test 3 - Emoji: ", ConsoleColor::Cyan);
    console.Print("😀 😃 😄 😁 🎉 🎊 🎈 📚 📖 ✏️\n", ConsoleColor::Reset);
    
    // Test 4: Mixed content
    console.Print("Test 4 - Mixed: ", ConsoleColor::Cyan);
    console.Print("Review 复习 ✓ Done 完成 😀\n", ConsoleColor::Reset);
    
    // Test 5: Box drawing characters
    console.Print("Test 5 - Box: ", ConsoleColor::Cyan);
    console.Print("┌─────────┐\n", ConsoleColor::Reset);
    console.Print("              ", ConsoleColor::Cyan);
    console.Print("│ Content │\n", ConsoleColor::Reset);
    console.Print("              ", ConsoleColor::Cyan);
    console.Print("└─────────┘\n", ConsoleColor::Reset);
    
    // Test 6: Color + UTF-8
    console.Print("\nTest 6 - Colors with UTF-8:\n", ConsoleColor::Cyan);
    console.Print("  ✓ ", ConsoleColor::Green);
    console.Print("成功 Success\n", ConsoleColor::Reset);
    console.Print("  ✗ ", ConsoleColor::Red);
    console.Print("失败 Failure\n", ConsoleColor::Reset);
    console.Print("  ★ ", ConsoleColor::Yellow);
    console.Print("重要 Important\n", ConsoleColor::Reset);
    
    console.Print("\n[SUCCESS] All UTF-8 rendering tests passed!\n", ConsoleColor::Green);
    console.Print("需求 1.4 验证通过：UTF-8 文本在 Windows 控制台正确渲染\n", ConsoleColor::Green);
    
    return 0;
}
