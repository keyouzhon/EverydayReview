#include "platform/file_system_adapter.h"
#include "platform/console_adapter.h"
#include <cassert>
#include <iostream>
#include <fstream>

void test_file_system_adapter(ConsoleAdapter& console) {
    FileSystemAdapter fs_adapter;
    
    // Test FileExists
    assert(fs_adapter.FileExists("README.md") && "README.md should exist");
    assert(!fs_adapter.FileExists("nonexistent_file.txt") && "Nonexistent file should not exist");
    
    // Create a temporary test file
    std::string test_file = "test_temp.md";
    {
        std::ofstream ofs(test_file);
        ofs << "# Test File\nThis is a test.";
    }
    
    // Test ReadFile
    std::string content = fs_adapter.ReadFile(test_file);
    assert(!content.empty() && "File content should not be empty");
    assert(content.find("Test File") != std::string::npos && "Content should contain 'Test File'");
    
    // Test GetCreationTime
    std::time_t creation_time = fs_adapter.GetCreationTime(test_file);
    assert(creation_time > 0 && "Creation time should be positive");
    
    // Clean up
    std::filesystem::remove(test_file);
    
    console.Print("[PASS] FileSystemAdapter tests passed\n", ConsoleColor::Green);
}

void test_console_adapter() {
    ConsoleAdapter console;
    
    // Test Initialize (should not throw)
    console.Initialize();
    
    // Test Print with colors
    console.Print("Testing console output: ", ConsoleColor::Reset);
    console.Print("Red", ConsoleColor::Red);
    console.Print(" ", ConsoleColor::Reset);
    console.Print("Green", ConsoleColor::Green);
    console.Print(" ", ConsoleColor::Reset);
    console.Print("Blue", ConsoleColor::Blue);
    console.Print("\n", ConsoleColor::Reset);
    
    // Test UTF-8 characters (Chinese, emoji, special symbols)
    console.Print("UTF-8 Test: ", ConsoleColor::Cyan);
    console.Print("中文测试 ", ConsoleColor::Reset);
    console.Print("✓ ✗ ★ ", ConsoleColor::Reset);
    console.Print("😀 🎉\n", ConsoleColor::Reset);
    
    // Test GetCursorX (should not throw)
    int cursor_x = console.GetCursorX();
    assert(cursor_x >= 0 && "Cursor X should be non-negative");
    
    console.Print("[PASS] ConsoleAdapter tests passed\n", ConsoleColor::Green);
}

int main() {
    try {
        ConsoleAdapter console;
        test_file_system_adapter(console);
        test_console_adapter();
        console.Print("\n[SUCCESS] All platform abstraction tests passed!\n", ConsoleColor::Green);
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "[FAIL] Test failed: " << e.what() << "\n";
        return 1;
    }
}
