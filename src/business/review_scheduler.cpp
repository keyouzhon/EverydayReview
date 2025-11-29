#include "business/review_scheduler.h"
#include <cmath>
#include <algorithm>

ReviewScheduler::ReviewScheduler(const FsrsParams& params) : params_(params) {}

void ReviewScheduler::ApplyReview(ReviewEntry& entry, ReviewRating rating, std::time_t now) {
    // Update last review time
    entry.last_review = now;
    
    // Handle first review (new card)
    if (entry.reps == 0) {
        // Initialize stability based on rating
        switch (rating) {
            case ReviewRating::Again:
                entry.stability = params_.init_stability_again;
                entry.lapses++;
                break;
            case ReviewRating::Hard:
                entry.stability = params_.init_stability_hard;
                break;
            case ReviewRating::Good:
                entry.stability = params_.init_stability_good;
                break;
            case ReviewRating::Easy:
                entry.stability = params_.init_stability_easy;
                break;
        }
        
        // Initialize difficulty
        entry.difficulty = params_.init_difficulty;
        entry.reps = 1;
    } else {
        // Update difficulty based on rating
        double difficulty_delta = 0.0;
        switch (rating) {
            case ReviewRating::Again:
                difficulty_delta = 1.0;
                entry.lapses++;
                break;
            case ReviewRating::Hard:
                difficulty_delta = 0.5;
                break;
            case ReviewRating::Good:
                difficulty_delta = 0.0;
                break;
            case ReviewRating::Easy:
                difficulty_delta = -0.5;
                break;
        }
        
        // Apply difficulty change with slope
        entry.difficulty += difficulty_delta * params_.difficulty_slope;
        
        // Clamp difficulty to valid range
        entry.difficulty = std::max(params_.min_difficulty, 
                                   std::min(params_.max_difficulty, entry.difficulty));
        
        // Update stability based on rating and current stability
        double stability_factor = 1.0;
        switch (rating) {
            case ReviewRating::Again:
                // Reset stability on lapse
                entry.stability = params_.init_stability_again;
                break;
            case ReviewRating::Hard:
                stability_factor = params_.hard_factor;
                entry.stability *= stability_factor;
                break;
            case ReviewRating::Good:
                stability_factor = params_.good_factor;
                entry.stability *= stability_factor;
                break;
            case ReviewRating::Easy:
                stability_factor = params_.easy_factor * params_.easy_bonus;
                entry.stability *= stability_factor;
                break;
        }
        
        entry.reps++;
    }
    
    // Calculate next review date based on stability
    // Interval = stability * ln(request_retention) / ln(0.9)
    // Simplified: interval ≈ stability (for 90% retention)
    double interval_days = entry.stability;
    
    // Convert days to seconds
    std::time_t interval_seconds = static_cast<std::time_t>(interval_days * 24 * 60 * 60);
    entry.due = now + interval_seconds;
}

std::vector<DueItem> ReviewScheduler::GetDueItems(const ReviewPlan& plan, std::time_t now) {
    std::vector<DueItem> due_items;
    
    for (const auto& [path, entry] : plan.entries) {
        // Check if the note is due (due time <= current time)
        if (entry.due <= now) {
            DueItem item;
            item.relative_path = path;
            item.due = entry.due;
            item.last_review = entry.last_review;
            item.stability = entry.stability;
            item.difficulty = entry.difficulty;
            item.reps = entry.reps;
            
            due_items.push_back(item);
        }
    }
    
    // Sort by due date (earliest first)
    std::sort(due_items.begin(), due_items.end(), 
              [](const DueItem& a, const DueItem& b) {
                  return a.due < b.due;
              });
    
    return due_items;
}
