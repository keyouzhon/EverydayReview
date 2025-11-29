#include "business/statistics_calculator.h"
#include <cmath>
#include <algorithm>

int StatisticsCalculator::CalculateStreak(const SessionState& state) {
    // For now, we only have the current session state
    // A proper implementation would need to load historical session files
    // and count consecutive days backwards from today
    // Since we don't have access to the file system here, we return 1 if there are reviews today
    if (state.total_reviews_today > 0) {
        return 1;
    }
    return 0;
}

int StatisticsCalculator::CalculateTotalReviews(const ReviewPlan& plan) {
    // Sum of all repetitions across all notes
    int total = 0;
    for (const auto& [path, entry] : plan.entries) {
        total += entry.reps;
    }
    return total;
}

double StatisticsCalculator::CalculateRetentionRate(const ReviewPlan& plan) {
    // Calculate average retention rate based on FSRS parameters
    // Retention rate is calculated using the formula: R = exp(-t/S)
    // where t is time since last review and S is stability
    
    if (plan.entries.empty()) {
        return 0.0;
    }
    
    std::time_t now = std::time(nullptr);
    double total_retention = 0.0;
    int count = 0;
    
    for (const auto& [path, entry] : plan.entries) {
        // Skip entries that have never been reviewed
        if (entry.reps == 0) {
            continue;
        }
        
        // Calculate time since last review in days
        double days_since_review = std::difftime(now, entry.last_review) / (24.0 * 3600.0);
        
        // Calculate retention using exponential decay: R = exp(-t/S)
        // where t is days since review and S is stability
        double retention = std::exp(-days_since_review / entry.stability);
        
        total_retention += retention;
        count++;
    }
    
    if (count == 0) {
        return 0.0;
    }
    
    // Return average retention rate as a percentage
    return (total_retention / count) * 100.0;
}

std::vector<int> StatisticsCalculator::GetReviewPressure(const ReviewPlan& plan, int days) {
    // Count how many notes are due on each of the next N days
    std::vector<int> pressure(days, 0);
    
    std::time_t now = std::time(nullptr);
    
    // Normalize to start of today (midnight)
    std::tm* now_tm = std::localtime(&now);
    now_tm->tm_hour = 0;
    now_tm->tm_min = 0;
    now_tm->tm_sec = 0;
    std::time_t today_start = std::mktime(now_tm);
    
    for (const auto& [path, entry] : plan.entries) {
        // Calculate which day this note is due
        double days_until_due = std::difftime(entry.due, today_start) / (24.0 * 3600.0);
        int day_index = static_cast<int>(std::floor(days_until_due));
        
        // If due within our forecast window, increment that day's count
        if (day_index >= 0 && day_index < days) {
            pressure[day_index]++;
        }
    }
    
    return pressure;
}
