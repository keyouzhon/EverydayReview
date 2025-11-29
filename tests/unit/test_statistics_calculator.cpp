#include "business/statistics_calculator.h"
#include <iostream>
#include <cassert>
#include <cmath>
#include <ctime>

// Helper function to create a time_t from days offset
std::time_t days_from_now(int days) {
    std::time_t now = std::time(nullptr);
    return now + (days * 24 * 3600);
}

// Helper function to create a time_t from days ago
std::time_t days_ago(int days) {
    return days_from_now(-days);
}

void test_calculate_total_reviews_empty_plan() {
    StatisticsCalculator calc;
    ReviewPlan plan;
    
    int total = calc.CalculateTotalReviews(plan);
    
    assert(total == 0);
    std::cout << "✓ CalculateTotalReviews with empty plan" << std::endl;
}

void test_calculate_total_reviews_single_entry() {
    StatisticsCalculator calc;
    ReviewPlan plan;
    
    ReviewEntry entry;
    entry.reps = 5;
    plan.entries["note1.md"] = entry;
    
    int total = calc.CalculateTotalReviews(plan);
    
    assert(total == 5);
    std::cout << "✓ CalculateTotalReviews with single entry" << std::endl;
}

void test_calculate_total_reviews_multiple_entries() {
    StatisticsCalculator calc;
    ReviewPlan plan;
    
    ReviewEntry entry1;
    entry1.reps = 5;
    plan.entries["note1.md"] = entry1;
    
    ReviewEntry entry2;
    entry2.reps = 3;
    plan.entries["note2.md"] = entry2;
    
    ReviewEntry entry3;
    entry3.reps = 7;
    plan.entries["note3.md"] = entry3;
    
    int total = calc.CalculateTotalReviews(plan);
    
    assert(total == 15);
    std::cout << "✓ CalculateTotalReviews with multiple entries" << std::endl;
}

void test_calculate_retention_rate_empty_plan() {
    StatisticsCalculator calc;
    ReviewPlan plan;
    
    double rate = calc.CalculateRetentionRate(plan);
    
    assert(rate == 0.0);
    std::cout << "✓ CalculateRetentionRate with empty plan" << std::endl;
}

void test_calculate_retention_rate_no_reviewed_notes() {
    StatisticsCalculator calc;
    ReviewPlan plan;
    
    ReviewEntry entry;
    entry.reps = 0;
    entry.stability = 2.5;
    plan.entries["note1.md"] = entry;
    
    double rate = calc.CalculateRetentionRate(plan);
    
    assert(rate == 0.0);
    std::cout << "✓ CalculateRetentionRate with no reviewed notes" << std::endl;
}

void test_calculate_retention_rate_recent_review() {
    StatisticsCalculator calc;
    ReviewPlan plan;
    
    ReviewEntry entry;
    entry.reps = 1;
    entry.last_review = days_ago(1);  // Reviewed 1 day ago
    entry.stability = 10.0;  // High stability
    plan.entries["note1.md"] = entry;
    
    double rate = calc.CalculateRetentionRate(plan);
    
    // With high stability and recent review, retention should be high
    assert(rate > 90.0);
    std::cout << "✓ CalculateRetentionRate with recent review (rate: " << rate << "%)" << std::endl;
}

void test_calculate_retention_rate_old_review() {
    StatisticsCalculator calc;
    ReviewPlan plan;
    
    ReviewEntry entry;
    entry.reps = 1;
    entry.last_review = days_ago(30);  // Reviewed 30 days ago
    entry.stability = 2.0;  // Low stability
    plan.entries["note1.md"] = entry;
    
    double rate = calc.CalculateRetentionRate(plan);
    
    // With low stability and old review, retention should be low
    assert(rate < 10.0);
    std::cout << "✓ CalculateRetentionRate with old review (rate: " << rate << "%)" << std::endl;
}

void test_get_review_pressure_empty_plan() {
    StatisticsCalculator calc;
    ReviewPlan plan;
    
    std::vector<int> pressure = calc.GetReviewPressure(plan, 7);
    
    assert(pressure.size() == 7);
    for (int count : pressure) {
        assert(count == 0);
    }
    std::cout << "✓ GetReviewPressure with empty plan" << std::endl;
}

void test_get_review_pressure_due_today() {
    StatisticsCalculator calc;
    ReviewPlan plan;
    
    ReviewEntry entry;
    entry.due = days_from_now(0);  // Due today
    plan.entries["note1.md"] = entry;
    
    std::vector<int> pressure = calc.GetReviewPressure(plan, 7);
    
    assert(pressure.size() == 7);
    assert(pressure[0] == 1);  // One note due today
    std::cout << "✓ GetReviewPressure with note due today" << std::endl;
}

void test_get_review_pressure_due_tomorrow() {
    StatisticsCalculator calc;
    ReviewPlan plan;
    
    ReviewEntry entry;
    entry.due = days_from_now(1);  // Due tomorrow
    plan.entries["note1.md"] = entry;
    
    std::vector<int> pressure = calc.GetReviewPressure(plan, 7);
    
    assert(pressure.size() == 7);
    assert(pressure[1] == 1);  // One note due tomorrow
    std::cout << "✓ GetReviewPressure with note due tomorrow" << std::endl;
}

void test_get_review_pressure_multiple_days() {
    StatisticsCalculator calc;
    ReviewPlan plan;
    
    ReviewEntry entry1;
    entry1.due = days_from_now(0);
    plan.entries["note1.md"] = entry1;
    
    ReviewEntry entry2;
    entry2.due = days_from_now(0);
    plan.entries["note2.md"] = entry2;
    
    ReviewEntry entry3;
    entry3.due = days_from_now(3);
    plan.entries["note3.md"] = entry3;
    
    ReviewEntry entry4;
    entry4.due = days_from_now(6);
    plan.entries["note4.md"] = entry4;
    
    std::vector<int> pressure = calc.GetReviewPressure(plan, 7);
    
    assert(pressure.size() == 7);
    assert(pressure[0] == 2);  // Two notes due today
    assert(pressure[1] == 0);
    assert(pressure[2] == 0);
    assert(pressure[3] == 1);  // One note due in 3 days
    assert(pressure[4] == 0);
    assert(pressure[5] == 0);
    assert(pressure[6] == 1);  // One note due in 6 days
    std::cout << "✓ GetReviewPressure with multiple days" << std::endl;
}

void test_get_review_pressure_outside_window() {
    StatisticsCalculator calc;
    ReviewPlan plan;
    
    ReviewEntry entry1;
    entry1.due = days_from_now(10);  // Outside 7-day window
    plan.entries["note1.md"] = entry1;
    
    ReviewEntry entry2;
    entry2.due = days_ago(5);  // In the past
    plan.entries["note2.md"] = entry2;
    
    std::vector<int> pressure = calc.GetReviewPressure(plan, 7);
    
    assert(pressure.size() == 7);
    for (int count : pressure) {
        assert(count == 0);  // Nothing in the 7-day window
    }
    std::cout << "✓ GetReviewPressure with notes outside window" << std::endl;
}

void test_calculate_streak_no_reviews() {
    StatisticsCalculator calc;
    SessionState state;
    state.total_reviews_today = 0;
    
    int streak = calc.CalculateStreak(state);
    
    assert(streak == 0);
    std::cout << "✓ CalculateStreak with no reviews" << std::endl;
}

void test_calculate_streak_has_reviews() {
    StatisticsCalculator calc;
    SessionState state;
    state.total_reviews_today = 5;
    
    int streak = calc.CalculateStreak(state);
    
    assert(streak == 1);
    std::cout << "✓ CalculateStreak with reviews" << std::endl;
}

int main() {
    std::cout << "Running Statistics Calculator Tests..." << std::endl;
    std::cout << std::endl;
    
    try {
        test_calculate_total_reviews_empty_plan();
        test_calculate_total_reviews_single_entry();
        test_calculate_total_reviews_multiple_entries();
        test_calculate_retention_rate_empty_plan();
        test_calculate_retention_rate_no_reviewed_notes();
        test_calculate_retention_rate_recent_review();
        test_calculate_retention_rate_old_review();
        test_get_review_pressure_empty_plan();
        test_get_review_pressure_due_today();
        test_get_review_pressure_due_tomorrow();
        test_get_review_pressure_multiple_days();
        test_get_review_pressure_outside_window();
        test_calculate_streak_no_reviews();
        test_calculate_streak_has_reviews();
        
        std::cout << std::endl;
        std::cout << "All tests passed!" << std::endl;
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "Test failed with exception: " << e.what() << std::endl;
        return 1;
    }
}
