#include "ui/table_renderer.h"
#include "platform/console_adapter.h"
#include <cassert>
#include <iostream>
#include <memory>
#include <sstream>

// Mock console adapter for testing
class MockConsoleAdapter : public IConsoleAdapter {
public:
    std::ostringstream output;
    
    void Initialize() override {}
    
    void Print(const std::string& text, ConsoleColor color = ConsoleColor::Reset) override {
        output << text;
    }
    
    int GetCursorX() override { return 0; }
    
    std::string ReadLine(const std::string& prompt) override { return ""; }
    
    std::string GetOutput() const { return output.str(); }
    
    void Clear() { output.str(""); output.clear(); }
};

void test_empty_items() {
    auto mock_console = std::make_shared<MockConsoleAdapter>();
    TableRenderer renderer(mock_console);
    
    std::vector<DueItem> items;
    renderer.RenderDueItems(items);
    
    std::string output = mock_console->GetOutput();
    assert(output.find("No due items") != std::string::npos);
    std::cout << "✓ test_empty_items passed\n";
}

void test_single_item() {
    auto mock_console = std::make_shared<MockConsoleAdapter>();
    TableRenderer renderer(mock_console);
    
    DueItem item;
    item.relative_path = "test/note.md";
    item.due = 1705305600;  // 2024-01-15 08:00:00
    item.last_review = 1705219200;  // 2024-01-14 08:00:00
    item.difficulty = 5.5;
    item.stability = 3.2;
    item.reps = 3;
    
    std::vector<DueItem> items = {item};
    renderer.RenderDueItems(items);
    
    std::string output = mock_console->GetOutput();
    assert(output.find("test/note.md") != std::string::npos);
    assert(output.find("5.50") != std::string::npos);
    assert(output.find("3.20") != std::string::npos);
    assert(output.find("Total items: 1") != std::string::npos);
    std::cout << "✓ test_single_item passed\n";
}

void test_multiple_items() {
    auto mock_console = std::make_shared<MockConsoleAdapter>();
    TableRenderer renderer(mock_console);
    
    std::vector<DueItem> items;
    
    for (int i = 0; i < 3; ++i) {
        DueItem item;
        item.relative_path = "note" + std::to_string(i) + ".md";
        item.due = 1705305600 + i * 86400;
        item.last_review = 1705219200;
        item.difficulty = 3.0 + i;
        item.stability = 2.0 + i;
        item.reps = i + 1;
        items.push_back(item);
    }
    
    renderer.RenderDueItems(items);
    
    std::string output = mock_console->GetOutput();
    assert(output.find("note0.md") != std::string::npos);
    assert(output.find("note1.md") != std::string::npos);
    assert(output.find("note2.md") != std::string::npos);
    assert(output.find("Total items: 3") != std::string::npos);
    std::cout << "✓ test_multiple_items passed\n";
}

void test_long_path_truncation() {
    auto mock_console = std::make_shared<MockConsoleAdapter>();
    TableRenderer renderer(mock_console);
    
    DueItem item;
    item.relative_path = "very/long/path/to/some/deeply/nested/directory/structure/note.md";
    item.due = 1705305600;
    item.last_review = 1705219200;
    item.difficulty = 5.0;
    item.stability = 3.0;
    item.reps = 1;
    
    std::vector<DueItem> items = {item};
    renderer.RenderDueItems(items);
    
    std::string output = mock_console->GetOutput();
    // Should contain ellipsis for truncation
    assert(output.find("...") != std::string::npos);
    std::cout << "✓ test_long_path_truncation passed\n";
}

void test_wide_characters() {
    auto mock_console = std::make_shared<MockConsoleAdapter>();
    TableRenderer renderer(mock_console);
    
    DueItem item;
    item.relative_path = "笔记/中文文件.md";  // Chinese characters
    item.due = 1705305600;
    item.last_review = 1705219200;
    item.difficulty = 4.5;
    item.stability = 2.5;
    item.reps = 2;
    
    std::vector<DueItem> items = {item};
    renderer.RenderDueItems(items);
    
    std::string output = mock_console->GetOutput();
    assert(output.find("笔记") != std::string::npos);
    assert(output.find("中文文件.md") != std::string::npos);
    std::cout << "✓ test_wide_characters passed\n";
}

int main() {
    std::cout << "Running TableRenderer tests...\n\n";
    
    test_empty_items();
    test_single_item();
    test_multiple_items();
    test_long_path_truncation();
    test_wide_characters();
    
    std::cout << "\n✓ All TableRenderer tests passed!\n";
    return 0;
}
