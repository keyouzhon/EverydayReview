#pragma once

#include "models.h"
#include "platform/console_adapter.h"
#include <vector>
#include <string>
#include <memory>

// Interface for table renderer
class ITableRenderer {
public:
    virtual ~ITableRenderer() = default;
    virtual void RenderDueItems(const std::vector<DueItem>& items) = 0;
};

// Table renderer implementation
class TableRenderer : public ITableRenderer {
public:
    explicit TableRenderer(std::shared_ptr<IConsoleAdapter> console);
    void RenderDueItems(const std::vector<DueItem>& items) override;

private:
    std::shared_ptr<IConsoleAdapter> console_;
    
    // Calculate display width of a UTF-8 string (handles wide characters)
    size_t CalculateDisplayWidth(const std::string& text) const;
    
    // Truncate text to fit within max_width with ellipsis
    std::string TruncateText(const std::string& text, size_t max_width) const;
    
    // Format timestamp as YYYY-MM-DD HH:MM
    std::string FormatTimestamp(std::time_t timestamp) const;
    
    // Get color for difficulty value
    ConsoleColor GetDifficultyColor(double difficulty) const;
    
    // Get color for stability value
    ConsoleColor GetStabilityColor(double stability) const;
    
    // Pad string to specified display width
    std::string PadToWidth(const std::string& text, size_t width) const;
    
    // Print a horizontal separator line
    void PrintSeparator(const std::vector<size_t>& column_widths);
    
    // Print a table row with proper alignment and colors
    void PrintRow(const std::vector<std::string>& cells, 
                  const std::vector<size_t>& column_widths,
                  const std::vector<ConsoleColor>& colors);
};
