#pragma once

#include "models.h"
#include "platform/console_adapter.h"
#include <memory>
#include <string>
#include <vector>

// Interface for statistics display
class IStatisticsDisplay {
public:
    virtual ~IStatisticsDisplay() = default;
    virtual void RenderStatistics(const StatisticsData& stats) = 0;
};

// Statistics display component
class StatisticsDisplay : public IStatisticsDisplay {
public:
    explicit StatisticsDisplay(std::shared_ptr<IConsoleAdapter> console);
    void RenderStatistics(const StatisticsData& stats) override;

private:
    std::shared_ptr<IConsoleAdapter> console_;
    
    // Render ASCII bar chart for review pressure
    void RenderBarChart(const std::vector<int>& pressure);
    
    // Get bar representation using block characters
    std::string GetBarString(int value, int max_value, int bar_width) const;
    
    // Format a statistic line with emoji and label
    void PrintStatLine(const std::string& emoji, const std::string& label, 
                       const std::string& value, ConsoleColor color);
};
