#include "business/review_scheduler.h"
#include <iostream>
#include <cassert>
#include <cmath>

// Helper function to check if two doubles are approximately equal
bool approx_equal(double a, double b, double epsilon = 0.01) {
    return std::abs(a - b) < epsilon;
}

void test_first_review_again() {
    FsrsParams params;
    ReviewScheduler scheduler(params);
    
    ReviewEntry entry;
    entry.created = 1000000;
    entry.reps = 0;
    
    std::time_t now = 1000000;
    scheduler.ApplyReview(entry, ReviewRating::Again, now);
    
    assert(entry.reps == 1);
    assert(entry.lapses == 1);
    assert(approx_equal(entry.stability, params.init_stability_again));
    assert(entry.last_review == now);
    assert(entry.due > now);
    
    std::cout << "✓ First review with 'Again' rating works correctly\n";
}

void test_first_review_good() {
    FsrsParams params;
    ReviewScheduler scheduler(params);
    
    ReviewEntry entry;
    entry.created = 1000000;
    entry.reps = 0;
    
    std::time_t now = 1000000;
    scheduler.ApplyReview(entry, ReviewRating::Good, now);
    
    assert(entry.reps == 1);
    assert(entry.lapses == 0);
    assert(approx_equal(entry.stability, params.init_stability_good));
    assert(entry.last_review == now);
    assert(entry.due > now);
    
    std::cout << "✓ First review with 'Good' rating works correctly\n";
}

void test_first_review_easy() {
    FsrsParams params;
    ReviewScheduler scheduler(params);
    
    ReviewEntry entry;
    entry.created = 1000000;
    entry.reps = 0;
    
    std::time_t now = 1000000;
    scheduler.ApplyReview(entry, ReviewRating::Easy, now);
    
    assert(entry.reps == 1);
    assert(entry.lapses == 0);
    assert(approx_equal(entry.stability, params.init_stability_easy));
    assert(entry.last_review == now);
    assert(entry.due > now);
    
    std::cout << "✓ First review with 'Easy' rating works correctly\n";
}

void test_subsequent_review_good() {
    FsrsParams params;
    ReviewScheduler scheduler(params);
    
    ReviewEntry entry;
    entry.created = 1000000;
    entry.reps = 1;
    entry.stability = 2.5;
    entry.difficulty = 5.0;
    
    std::time_t now = 1000000;
    scheduler.ApplyReview(entry, ReviewRating::Good, now);
    
    assert(entry.reps == 2);
    assert(entry.lapses == 0);
    // Stability should increase by good_factor
    assert(approx_equal(entry.stability, 2.5 * params.good_factor));
    // Difficulty should remain the same for 'Good'
    assert(approx_equal(entry.difficulty, 5.0));
    
    std::cout << "✓ Subsequent review with 'Good' rating works correctly\n";
}

void test_subsequent_review_easy() {
    FsrsParams params;
    ReviewScheduler scheduler(params);
    
    ReviewEntry entry;
    entry.created = 1000000;
    entry.reps = 1;
    entry.stability = 2.5;
    entry.difficulty = 5.0;
    
    std::time_t now = 1000000;
    scheduler.ApplyReview(entry, ReviewRating::Easy, now);
    
    assert(entry.reps == 2);
    // Stability should increase by easy_factor * easy_bonus
    assert(approx_equal(entry.stability, 2.5 * params.easy_factor * params.easy_bonus));
    // Difficulty should decrease for 'Easy'
    assert(entry.difficulty < 5.0);
    
    std::cout << "✓ Subsequent review with 'Easy' rating works correctly\n";
}

void test_subsequent_review_again() {
    FsrsParams params;
    ReviewScheduler scheduler(params);
    
    ReviewEntry entry;
    entry.created = 1000000;
    entry.reps = 1;
    entry.stability = 2.5;
    entry.difficulty = 5.0;
    
    std::time_t now = 1000000;
    scheduler.ApplyReview(entry, ReviewRating::Again, now);
    
    assert(entry.reps == 2);
    assert(entry.lapses == 1);
    // Stability should reset on lapse
    assert(approx_equal(entry.stability, params.init_stability_again));
    // Difficulty should increase for 'Again'
    assert(entry.difficulty > 5.0);
    
    std::cout << "✓ Subsequent review with 'Again' rating works correctly\n";
}

void test_difficulty_clamping() {
    FsrsParams params;
    ReviewScheduler scheduler(params);
    
    ReviewEntry entry;
    entry.created = 1000000;
    entry.reps = 1;
    entry.stability = 2.5;
    entry.difficulty = 9.8;  // Near max
    
    std::time_t now = 1000000;
    scheduler.ApplyReview(entry, ReviewRating::Again, now);
    
    // Difficulty should be clamped to max_difficulty
    assert(entry.difficulty <= params.max_difficulty);
    
    std::cout << "✓ Difficulty clamping works correctly\n";
}

void test_get_due_items_empty() {
    FsrsParams params;
    ReviewScheduler scheduler(params);
    
    ReviewPlan plan;
    std::time_t now = 1000000;
    
    auto due_items = scheduler.GetDueItems(plan, now);
    assert(due_items.empty());
    
    std::cout << "✓ GetDueItems returns empty for empty plan\n";
}

void test_get_due_items_with_due_notes() {
    FsrsParams params;
    ReviewScheduler scheduler(params);
    
    ReviewPlan plan;
    
    // Add a due note
    ReviewEntry entry1;
    entry1.due = 900000;  // Past due
    entry1.stability = 2.5;
    entry1.difficulty = 5.0;
    entry1.reps = 1;
    plan.entries["note1.md"] = entry1;
    
    // Add a not-yet-due note
    ReviewEntry entry2;
    entry2.due = 2000000;  // Future
    entry2.stability = 3.0;
    entry2.difficulty = 4.0;
    entry2.reps = 2;
    plan.entries["note2.md"] = entry2;
    
    std::time_t now = 1000000;
    auto due_items = scheduler.GetDueItems(plan, now);
    
    assert(due_items.size() == 1);
    assert(due_items[0].relative_path == "note1.md");
    assert(approx_equal(due_items[0].stability, 2.5));
    assert(approx_equal(due_items[0].difficulty, 5.0));
    
    std::cout << "✓ GetDueItems correctly filters due notes\n";
}

void test_get_due_items_sorting() {
    FsrsParams params;
    ReviewScheduler scheduler(params);
    
    ReviewPlan plan;
    
    // Add notes with different due dates
    ReviewEntry entry1;
    entry1.due = 950000;
    plan.entries["note1.md"] = entry1;
    
    ReviewEntry entry2;
    entry2.due = 900000;  // Earlier
    plan.entries["note2.md"] = entry2;
    
    ReviewEntry entry3;
    entry3.due = 980000;
    plan.entries["note3.md"] = entry3;
    
    std::time_t now = 1000000;
    auto due_items = scheduler.GetDueItems(plan, now);
    
    assert(due_items.size() == 3);
    // Should be sorted by due date (earliest first)
    assert(due_items[0].relative_path == "note2.md");
    assert(due_items[1].relative_path == "note1.md");
    assert(due_items[2].relative_path == "note3.md");
    
    std::cout << "✓ GetDueItems sorts by due date correctly\n";
}

int main() {
    std::cout << "Running Review Scheduler Tests...\n\n";
    
    try {
        test_first_review_again();
        test_first_review_good();
        test_first_review_easy();
        test_subsequent_review_good();
        test_subsequent_review_easy();
        test_subsequent_review_again();
        test_difficulty_clamping();
        test_get_due_items_empty();
        test_get_due_items_with_due_notes();
        test_get_due_items_sorting();
        
        std::cout << "\n✅ All Review Scheduler tests passed!\n";
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "\n❌ Test failed with exception: " << e.what() << "\n";
        return 1;
    }
}
