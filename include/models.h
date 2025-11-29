#pragma once

#include <ctime>
#include <map>
#include <string>
#include <vector>

// Review rating enum
enum class ReviewRating : int {
    Again = 0,
    Hard = 1,
    Good = 2,
    Easy = 3
};

// FSRS parameters
struct FsrsParams {
    double request_retention = 0.9;
    double init_difficulty = 5.0;
    double min_difficulty = 1.0;
    double max_difficulty = 10.0;
    double init_stability_again = 0.5;
    double init_stability_hard = 1.2;
    double init_stability_good = 2.5;
    double init_stability_easy = 3.5;
    double hard_factor = 0.8;
    double good_factor = 1.2;
    double easy_factor = 1.6;
    double easy_bonus = 0.8;
    double difficulty_slope = 0.15;
};

// Review entry for a single note
struct ReviewEntry {
    std::time_t created{};
    std::time_t last_review{};
    std::time_t due{};
    double difficulty{5.0};
    double stability{2.5};
    int reps{0};
    int lapses{0};
};

// Session state for tracking daily progress
struct SessionState {
    std::string date;                              // YYYY-MM-DD
    std::vector<std::string> reviewed_today;       // file paths
    std::map<std::string, ReviewRating> ratings;   // path -> rating
    int total_reviews_today{0};
    std::time_t session_start{};
    std::time_t last_update{};
};

// Content hash map for detecting file changes
struct ContentHashMap {
    std::map<std::string, uint64_t> file_hashes;  // path -> SimHash
    std::time_t last_updated{};
};

// Review plan containing all entries
struct ReviewPlan {
    std::map<std::string, ReviewEntry> entries;   // path -> entry
};

// Due item for display
struct DueItem {
    std::string relative_path;
    std::time_t due{};
    std::time_t last_review{};
    double stability{};
    double difficulty{};
    int reps{};
};

// Statistics data
struct StatisticsData {
    int consecutive_days{0};
    int total_reviews{0};
    double retention_rate{0.0};
    std::vector<int> future_pressure;  // next 7 days
};

// Console color enum
enum class ConsoleColor {
    Reset,
    Bold,
    Red,
    Green,
    Yellow,
    Blue,
    Cyan,
    White,
    Gray
};
