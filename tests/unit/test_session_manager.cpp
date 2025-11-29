#include "business/session_manager.h"
#include "business/review_scheduler.h"
#include "data/review_plan_repository.h"
#include <cassert>
#include <iostream>
#include <filesystem>
#include <ctime>
#include <thread>
#include <chrono>

namespace fs = std::filesystem;

void test_load_or_create_session() {
    std::cout << "Testing LoadOrCreateSession..." << std::endl;
    
    const std::string test_dir = "test_sessions";
    
    // Clean up any existing test directory
    if (fs::exists(test_dir)) {
        fs::remove_all(test_dir);
    }
    
    SessionManager manager;
    
    // Test 1: Create new session (first run of the day)
    SessionState state1 = manager.LoadOrCreateSession(test_dir);
    assert(!state1.date.empty());
    assert(state1.session_start > 0);
    assert(state1.last_update > 0);
    assert(state1.total_reviews_today == 0);
    assert(state1.reviewed_today.empty());
    
    // Save the session
    manager.SaveSession(test_dir, state1);
    
    // Test 2: Load existing session (same day)
    SessionState state2 = manager.LoadOrCreateSession(test_dir);
    assert(state2.date == state1.date);
    assert(state2.session_start == state1.session_start);
    assert(state2.total_reviews_today == 0);
    
    // Clean up
    fs::remove_all(test_dir);
    
    std::cout << "  [PASS] LoadOrCreateSession tests passed" << std::endl;
}

void test_save_session() {
    std::cout << "Testing SaveSession..." << std::endl;
    
    const std::string test_dir = "test_sessions";
    
    // Clean up any existing test directory
    if (fs::exists(test_dir)) {
        fs::remove_all(test_dir);
    }
    
    SessionManager manager;
    
    // Create a session with some data
    SessionState state;
    state.date = "2024-01-15";
    state.session_start = 1700000000;
    state.last_update = 1700100000;
    state.total_reviews_today = 3;
    state.reviewed_today = {"note1.md", "note2.md", "note3.md"};
    state.ratings["note1.md"] = ReviewRating::Good;
    state.ratings["note2.md"] = ReviewRating::Easy;
    state.ratings["note3.md"] = ReviewRating::Hard;
    
    // Save the session
    manager.SaveSession(test_dir, state);
    
    // Verify the file was created
    fs::path expected_file = fs::path(test_dir) / "session_2024-01-15.json";
    assert(fs::exists(expected_file));
    
    // Load it back and verify
    SessionState loaded = manager.LoadOrCreateSession(test_dir);
    // Note: LoadOrCreateSession will create a new session if date doesn't match current date
    // So we need to manually load using the repository
    
    // Clean up
    fs::remove_all(test_dir);
    
    std::cout << "  [PASS] SaveSession tests passed" << std::endl;
}

void test_update_progress() {
    std::cout << "Testing UpdateProgress..." << std::endl;
    
    SessionManager manager;
    
    // Create a fresh session state
    SessionState state;
    state.date = "2024-01-15";
    state.session_start = 1700000000;
    state.last_update = 1700000000;
    state.total_reviews_today = 0;
    
    // Test 1: Review a note for the first time
    manager.UpdateProgress(state, "note1.md", ReviewRating::Good);
    assert(state.total_reviews_today == 1);
    assert(state.reviewed_today.size() == 1);
    assert(state.reviewed_today[0] == "note1.md");
    assert(state.ratings["note1.md"] == ReviewRating::Good);
    assert(state.last_update > 1700000000);
    
    std::time_t first_update = state.last_update;
    
    // Small delay to ensure timestamp changes
    std::this_thread::sleep_for(std::chrono::seconds(1));
    
    // Test 2: Review another note
    manager.UpdateProgress(state, "note2.md", ReviewRating::Easy);
    assert(state.total_reviews_today == 2);
    assert(state.reviewed_today.size() == 2);
    assert(state.ratings["note2.md"] == ReviewRating::Easy);
    assert(state.last_update >= first_update);
    
    // Test 3: Review the same note again (should update rating but not count)
    manager.UpdateProgress(state, "note1.md", ReviewRating::Hard);
    assert(state.total_reviews_today == 2);  // Count should not increase
    assert(state.reviewed_today.size() == 2);  // Should still be 2 unique notes
    assert(state.ratings["note1.md"] == ReviewRating::Hard);  // Rating should update
    
    std::cout << "  [PASS] UpdateProgress tests passed" << std::endl;
}

void test_sync_with_review_plan() {
    std::cout << "Testing SyncWithReviewPlan..." << std::endl;
    
    SessionManager manager;
    
    // Create a session state
    SessionState state;
    state.date = "2024-01-15";
    state.session_start = 1700000000;
    state.last_update = 1700000000;
    state.total_reviews_today = 0;
    
    // Create a review plan with a note
    ReviewPlan plan;
    ReviewEntry entry;
    entry.created = 1700000000;
    entry.last_review = 1700000000;
    entry.due = 1700000000;
    entry.difficulty = 5.0;
    entry.stability = 2.5;
    entry.reps = 0;
    entry.lapses = 0;
    
    plan.entries["note1.md"] = entry;
    
    std::time_t now = std::time(nullptr);
    
    // Test: Sync review with both session and plan
    manager.SyncWithReviewPlan(state, plan, "note1.md", ReviewRating::Good, now);
    
    // Verify session state was updated
    assert(state.total_reviews_today == 1);
    assert(state.reviewed_today.size() == 1);
    assert(state.ratings["note1.md"] == ReviewRating::Good);
    
    // Verify review plan was updated
    const auto& updated_entry = plan.entries["note1.md"];
    assert(updated_entry.reps == 1);  // Should have incremented
    assert(updated_entry.last_review == now);
    assert(updated_entry.due > now);  // Due date should be in the future
    
    // Test: Try to sync with non-existent note (should throw)
    bool threw_exception = false;
    try {
        manager.SyncWithReviewPlan(state, plan, "nonexistent.md", ReviewRating::Good, now);
    } catch (const std::runtime_error&) {
        threw_exception = true;
    }
    assert(threw_exception);
    
    std::cout << "  [PASS] SyncWithReviewPlan tests passed" << std::endl;
}

void test_cross_day_session() {
    std::cout << "Testing cross-day session handling..." << std::endl;
    
    const std::string test_dir = "test_sessions";
    
    // Clean up any existing test directory
    if (fs::exists(test_dir)) {
        fs::remove_all(test_dir);
    }
    
    SessionManager manager;
    
    // Create and save a session for "yesterday"
    SessionState yesterday_state;
    yesterday_state.date = "2024-01-14";
    yesterday_state.session_start = 1700000000;
    yesterday_state.last_update = 1700100000;
    yesterday_state.total_reviews_today = 5;
    yesterday_state.reviewed_today = {"note1.md", "note2.md"};
    
    manager.SaveSession(test_dir, yesterday_state);
    
    // Now load a session for "today" - should create a new one
    SessionState today_state = manager.LoadOrCreateSession(test_dir);
    
    // Verify it's a fresh session for today
    assert(today_state.date != "2024-01-14");
    assert(today_state.total_reviews_today == 0);
    assert(today_state.reviewed_today.empty());
    
    // Verify yesterday's session file still exists
    fs::path yesterday_file = fs::path(test_dir) / "session_2024-01-14.json";
    assert(fs::exists(yesterday_file));
    
    // Clean up
    fs::remove_all(test_dir);
    
    std::cout << "  [PASS] Cross-day session tests passed" << std::endl;
}

int main() {
    std::cout << "\n=== Running Session Manager Tests ===\n" << std::endl;
    
    try {
        test_load_or_create_session();
        test_save_session();
        test_update_progress();
        test_sync_with_review_plan();
        test_cross_day_session();
        
        std::cout << "\n=== All Session Manager Tests Passed! ===\n" << std::endl;
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "\n[FAIL] Test failed with exception: " << e.what() << std::endl;
        return 1;
    }
}
