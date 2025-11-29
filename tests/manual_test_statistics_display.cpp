#include "ui/statistics_display.h"
#include "platform/console_adapter.h"
#include <memory>
#include <iostream>

int main() {
    // Create console adapter
    auto console = std::make_shared<ConsoleAdapter>();
    console->Initialize();
    
    // Create statistics display
    StatisticsDisplay display(console);
    
    // Test case 1: Normal statistics
    std::cout << "\n=== Test Case 1: Normal Statistics ===" << std::endl;
    StatisticsData stats1;
    stats1.consecutive_days = 7;
    stats1.total_reviews = 156;
    stats1.retention_rate = 88.5;
    stats1.future_pressure = {12, 18, 15, 10, 8, 5, 14};
    display.RenderStatistics(stats1);
    
    // Test case 2: High pressure
    std::cout << "\n=== Test Case 2: High Pressure ===" << std::endl;
    StatisticsData stats2;
    stats2.consecutive_days = 15;
    stats2.total_reviews = 320;
    stats2.retention_rate = 92.3;
    stats2.future_pressure = {45, 50, 38, 42, 35, 30, 28};
    display.RenderStatistics(stats2);
    
    // Test case 3: Low retention
    std::cout << "\n=== Test Case 3: Low Retention ===" << std::endl;
    StatisticsData stats3;
    stats3.consecutive_days = 3;
    stats3.total_reviews = 45;
    stats3.retention_rate = 65.2;
    stats3.future_pressure = {5, 8, 3, 2, 1, 0, 4};
    display.RenderStatistics(stats3);
    
    // Test case 4: Empty pressure
    std::cout << "\n=== Test Case 4: Empty Pressure ===" << std::endl;
    StatisticsData stats4;
    stats4.consecutive_days = 1;
    stats4.total_reviews = 10;
    stats4.retention_rate = 95.0;
    stats4.future_pressure = {};
    display.RenderStatistics(stats4);
    
    return 0;
}
