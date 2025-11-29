#include "business/session_manager.h"
#include "business/review_scheduler.h"
#include "data/session_state_repository.h"
#include <ctime>
#include <iomanip>
#include <sstream>
#include <algorithm>
#include <stdexcept>

namespace {
    // Get current date as YYYY-MM-DD string
    std::string GetCurrentDate() {
        std::time_t now = std::time(nullptr);
        std::tm* local_time = std::localtime(&now);
        
        std::ostringstream oss;
        oss << std::put_time(local_time, "%Y-%m-%d");
        return oss.str();
    }
    
    // Build session file path for a given date
    fs::path GetSessionFilePath(const fs::path& session_dir, const std::string& date) {
        return session_dir / ("session_" + date + ".json");
    }
}

SessionState SessionManager::LoadOrCreateSession(const fs::path& session_dir) {
    // Ensure session directory exists
    if (!fs::exists(session_dir)) {
        fs::create_directories(session_dir);
    }
    
    // Get current date
    std::string current_date = GetCurrentDate();
    fs::path session_file = GetSessionFilePath(session_dir, current_date);
    
    // Try to load existing session for today
    SessionStateRepository repo;
    SessionState state = repo.Load(session_file);
    
    // Check if we loaded a valid session for today
    if (state.date == current_date && state.session_start > 0) {
        // Valid session exists for today, update last_update time
        state.last_update = std::time(nullptr);
        return state;
    }
    
    // Create new session for today
    SessionState new_state;
    new_state.date = current_date;
    new_state.session_start = std::time(nullptr);
    new_state.last_update = new_state.session_start;
    new_state.total_reviews_today = 0;
    
    return new_state;
}

void SessionManager::SaveSession(const fs::path& session_dir, const SessionState& state) {
    // Ensure session directory exists
    if (!fs::exists(session_dir)) {
        fs::create_directories(session_dir);
    }
    
    // Build session file path
    fs::path session_file = GetSessionFilePath(session_dir, state.date);
    
    // Save using repository
    SessionStateRepository repo;
    repo.Save(session_file, state);
}

void SessionManager::UpdateProgress(SessionState& state, const std::string& path, ReviewRating rating) {
    // Update last_update timestamp
    state.last_update = std::time(nullptr);
    
    // Check if this note was already reviewed today
    auto it = std::find(state.reviewed_today.begin(), state.reviewed_today.end(), path);
    
    if (it == state.reviewed_today.end()) {
        // First time reviewing this note today
        state.reviewed_today.push_back(path);
        state.total_reviews_today++;
    }
    
    // Update or add rating for this note
    state.ratings[path] = rating;
}

void SessionManager::SyncWithReviewPlan(SessionState& state, ReviewPlan& plan, 
                                       const std::string& path, ReviewRating rating,
                                       std::time_t now) {
    // First, update the session state
    UpdateProgress(state, path, rating);
    
    // Then, update the review plan entry
    auto it = plan.entries.find(path);
    if (it == plan.entries.end()) {
        throw std::runtime_error("Note not found in review plan: " + path);
    }
    
    // Apply FSRS algorithm to update the review entry
    FsrsParams params;  // Use default FSRS parameters
    ReviewScheduler scheduler(params);
    scheduler.ApplyReview(it->second, rating, now);
}
