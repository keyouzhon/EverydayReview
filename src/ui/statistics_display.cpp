#include "ui/statistics_display.h"
#include <algorithm>
#include <sstream>
#include <iomanip>
#include <cmath>

StatisticsDisplay::StatisticsDisplay(std::shared_ptr<IConsoleAdapter> console)
    : console_(console) {}

void StatisticsDisplay::RenderStatistics(const StatisticsData& stats) {
    console_->Print("\n", ConsoleColor::Reset);
    console_->Print("═══════════════════════════════════════════════════════════\n", ConsoleColor::Cyan);
    console_->Print("                    📊 复习统计                           \n", ConsoleColor::Bold);
    console_->Print("═══════════════════════════════════════════════════════════\n", ConsoleColor::Cyan);
    console_->Print("\n", ConsoleColor::Reset);
    
    // Display consecutive days streak
    std::ostringstream streak_value;
    streak_value << stats.consecutive_days << " 天";
    PrintStatLine("🔥", "连续复习天数", streak_value.str(), ConsoleColor::Yellow);
    
    // Display total reviews
    std::ostringstream total_value;
    total_value << stats.total_reviews << " 次";
    PrintStatLine("📚", "总复习次数", total_value.str(), ConsoleColor::Green);
    
    // Display retention rate
    std::ostringstream retention_value;
    retention_value << std::fixed << std::setprecision(1) << stats.retention_rate << "%";
    ConsoleColor retention_color = ConsoleColor::Green;
    if (stats.retention_rate < 70.0) {
        retention_color = ConsoleColor::Red;
    } else if (stats.retention_rate < 85.0) {
        retention_color = ConsoleColor::Yellow;
    }
    PrintStatLine("🧠", "记忆保留率", retention_value.str(), retention_color);
    
    // Display review pressure forecast
    console_->Print("\n", ConsoleColor::Reset);
    console_->Print("📅 未来7天复习压力预测:\n", ConsoleColor::Bold);
    console_->Print("\n", ConsoleColor::Reset);
    
    RenderBarChart(stats.future_pressure);
    
    console_->Print("\n", ConsoleColor::Reset);
    console_->Print("═══════════════════════════════════════════════════════════\n", ConsoleColor::Cyan);
    console_->Print("\n", ConsoleColor::Reset);
}

void StatisticsDisplay::RenderBarChart(const std::vector<int>& pressure) {
    if (pressure.empty()) {
        console_->Print("  没有数据\n", ConsoleColor::Gray);
        return;
    }
    
    // Find max value for scaling
    int max_value = *std::max_element(pressure.begin(), pressure.end());
    if (max_value == 0) {
        max_value = 1; // Avoid division by zero
    }
    
    // Bar width in characters
    const int bar_width = 40;
    
    // Day labels
    const std::vector<std::string> day_labels = {
        "今天", "明天", "后天", "第4天", "第5天", "第6天", "第7天"
    };
    
    // Render each day's bar
    for (size_t i = 0; i < pressure.size() && i < day_labels.size(); ++i) {
        // Print day label
        console_->Print("  ", ConsoleColor::Reset);
        console_->Print(day_labels[i], ConsoleColor::Cyan);
        console_->Print(": ", ConsoleColor::Reset);
        
        // Pad label to align bars (Chinese chars count as 2 width each)
        size_t label_width = day_labels[i].length() * 2;
        size_t target_width = 14; // Target width for alignment
        std::string padding;
        if (label_width < target_width) {
            padding = std::string(target_width - label_width, ' ');
        }
        console_->Print(padding, ConsoleColor::Reset);
        
        // Get bar string
        std::string bar = GetBarString(pressure[i], max_value, bar_width);
        
        // Choose color based on pressure level
        ConsoleColor bar_color = ConsoleColor::Green;
        if (pressure[i] > max_value * 0.7) {
            bar_color = ConsoleColor::Red;
        } else if (pressure[i] > max_value * 0.4) {
            bar_color = ConsoleColor::Yellow;
        }
        
        console_->Print(bar, bar_color);
        
        // Print count
        std::ostringstream count_str;
        count_str << " " << pressure[i];
        console_->Print(count_str.str(), ConsoleColor::White);
        console_->Print("\n", ConsoleColor::Reset);
    }
}

std::string StatisticsDisplay::GetBarString(int value, int max_value, int bar_width) const {
    if (max_value == 0 || value == 0) {
        return "";
    }
    
    // Calculate bar length proportional to value
    double ratio = static_cast<double>(value) / static_cast<double>(max_value);
    int filled_width = static_cast<int>(std::round(ratio * bar_width));
    
    // Use block characters: █ for filled portion
    std::string bar;
    for (int i = 0; i < filled_width; ++i) {
        bar += "█";
    }
    
    return bar;
}

void StatisticsDisplay::PrintStatLine(const std::string& emoji, const std::string& label, 
                                      const std::string& value, ConsoleColor color) {
    console_->Print("  ", ConsoleColor::Reset);
    console_->Print(emoji + " ", ConsoleColor::Reset);
    console_->Print(label + ": ", ConsoleColor::White);
    console_->Print(value, color);
    console_->Print("\n", ConsoleColor::Reset);
}
