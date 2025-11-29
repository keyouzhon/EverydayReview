#include "ui/statistics_display.h"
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
    
    void Print(const std::string& text, ConsoleColor color) override {
        output << text;
    }
    
    int GetCursorX() override { return 0; }
    
    std::string ReadLine(const std::string& prompt) override {
        return "";
    }
    
    std::string GetOutput() const {
        return output.str();
    }
    
    void ClearOutput() {
        output.str("");
        output.clear();
    }
};

void test_render_basic_statistics() {
    auto mock_console = std::make_shared<MockConsoleAdapter>();
    StatisticsDisplay display(mock_console);
    
    StatisticsData stats;
    stats.consecutive_days = 5;
    stats.total_reviews = 42;
    stats.retention_rate = 87.5;
    stats.future_pressure = {10, 15, 8, 12, 5, 3, 7};
    
    display.RenderStatistics(stats);
    
    std::string output = mock_console->GetOutput();
    
    // Check that output contains key elements
    assert(output.find("复习统计") != std::string::npos);
    assert(output.find("5 天") != std::string::npos);
    assert(output.find("42 次") != std::string::npos);
    assert(output.find("87.5%") != std::string::npos);
    assert(output.find("未来7天复习压力预测") != std::string::npos);
    
    std::cout << "✓ test_render_basic_statistics passed" << std::endl;
}

void test_render_empty_pressure() {
    auto mock_console = std::make_shared<MockConsoleAdapter>();
    StatisticsDisplay display(mock_console);
    
    StatisticsData stats;
    stats.consecutive_days = 0;
    stats.total_reviews = 0;
    stats.retention_rate = 0.0;
    stats.future_pressure = {};
    
    display.RenderStatistics(stats);
    
    std::string output = mock_console->GetOutput();
    
    // Should still render without crashing
    assert(output.find("复习统计") != std::string::npos);
    
    std::cout << "✓ test_render_empty_pressure passed" << std::endl;
}

void test_render_zero_pressure() {
    auto mock_console = std::make_shared<MockConsoleAdapter>();
    StatisticsDisplay display(mock_console);
    
    StatisticsData stats;
    stats.consecutive_days = 1;
    stats.total_reviews = 5;
    stats.retention_rate = 95.0;
    stats.future_pressure = {0, 0, 0, 0, 0, 0, 0};
    
    display.RenderStatistics(stats);
    
    std::string output = mock_console->GetOutput();
    
    // Should render without crashing even with all zeros
    assert(output.find("复习统计") != std::string::npos);
    assert(output.find("95.0%") != std::string::npos);
    
    std::cout << "✓ test_render_zero_pressure passed" << std::endl;
}

void test_render_high_pressure() {
    auto mock_console = std::make_shared<MockConsoleAdapter>();
    StatisticsDisplay display(mock_console);
    
    StatisticsData stats;
    stats.consecutive_days = 10;
    stats.total_reviews = 100;
    stats.retention_rate = 92.3;
    stats.future_pressure = {50, 45, 40, 35, 30, 25, 20};
    
    display.RenderStatistics(stats);
    
    std::string output = mock_console->GetOutput();
    
    // Check that all pressure values are present
    assert(output.find("50") != std::string::npos);
    assert(output.find("45") != std::string::npos);
    assert(output.find("20") != std::string::npos);
    
    std::cout << "✓ test_render_high_pressure passed" << std::endl;
}

int main() {
    std::cout << "Running StatisticsDisplay tests..." << std::endl;
    
    try {
        test_render_basic_statistics();
        test_render_empty_pressure();
        test_render_zero_pressure();
        test_render_high_pressure();
        
        std::cout << "\nAll tests passed!" << std::endl;
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "Test failed with exception: " << e.what() << std::endl;
        return 1;
    }
}
