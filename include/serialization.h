#pragma once

#include "models.h"
#include <nlohmann/json.hpp>
#include <fstream>
#include <sstream>
#include <iomanip>

// JSON serialization for ReviewRating
inline void to_json(nlohmann::json& j, const ReviewRating& rating) {
    j = static_cast<int>(rating);
}

inline void from_json(const nlohmann::json& j, ReviewRating& rating) {
    rating = static_cast<ReviewRating>(j.get<int>());
}

// JSON serialization for ReviewEntry
inline void to_json(nlohmann::json& j, const ReviewEntry& entry) {
    j = nlohmann::json{
        {"created", entry.created},
        {"last_review", entry.last_review},
        {"due", entry.due},
        {"difficulty", entry.difficulty},
        {"stability", entry.stability},
        {"reps", entry.reps},
        {"lapses", entry.lapses}
    };
}

inline void from_json(const nlohmann::json& j, ReviewEntry& entry) {
    j.at("created").get_to(entry.created);
    j.at("last_review").get_to(entry.last_review);
    j.at("due").get_to(entry.due);
    j.at("difficulty").get_to(entry.difficulty);
    j.at("stability").get_to(entry.stability);
    j.at("reps").get_to(entry.reps);
    j.at("lapses").get_to(entry.lapses);
}

// JSON serialization for SessionState
inline void to_json(nlohmann::json& j, const SessionState& state) {
    j = nlohmann::json{
        {"date", state.date},
        {"reviewed_today", state.reviewed_today},
        {"ratings", state.ratings},
        {"total_reviews_today", state.total_reviews_today},
        {"session_start", state.session_start},
        {"last_update", state.last_update}
    };
}

inline void from_json(const nlohmann::json& j, SessionState& state) {
    j.at("date").get_to(state.date);
    j.at("reviewed_today").get_to(state.reviewed_today);
    j.at("ratings").get_to(state.ratings);
    j.at("total_reviews_today").get_to(state.total_reviews_today);
    j.at("session_start").get_to(state.session_start);
    j.at("last_update").get_to(state.last_update);
}

// JSON serialization for ContentHashMap
inline void to_json(nlohmann::json& j, const ContentHashMap& map) {
    j = nlohmann::json{
        {"file_hashes", map.file_hashes},
        {"last_updated", map.last_updated}
    };
}

inline void from_json(const nlohmann::json& j, ContentHashMap& map) {
    j.at("file_hashes").get_to(map.file_hashes);
    j.at("last_updated").get_to(map.last_updated);
}

// JSON serialization for ReviewPlan
inline void to_json(nlohmann::json& j, const ReviewPlan& plan) {
    j = nlohmann::json{
        {"entries", plan.entries}
    };
}

inline void from_json(const nlohmann::json& j, ReviewPlan& plan) {
    j.at("entries").get_to(plan.entries);
}

// TSV serialization utilities for ReviewPlan
namespace tsv {

// Convert ReviewEntry to TSV line
inline std::string entry_to_tsv(const std::string& path, const ReviewEntry& entry) {
    std::ostringstream oss;
    oss << path << '\t'
        << entry.created << '\t'
        << entry.last_review << '\t'
        << entry.due << '\t'
        << std::fixed << std::setprecision(2) << entry.difficulty << '\t'
        << std::fixed << std::setprecision(2) << entry.stability << '\t'
        << entry.reps << '\t'
        << entry.lapses;
    return oss.str();
}

// Parse TSV line to ReviewEntry
inline bool parse_tsv_line(const std::string& line, std::string& path, ReviewEntry& entry) {
    std::istringstream iss(line);
    std::string token;
    std::vector<std::string> tokens;
    
    while (std::getline(iss, token, '\t')) {
        tokens.push_back(token);
    }
    
    // Expected format: path, created, last_review, due, difficulty, stability, reps, lapses
    if (tokens.size() != 8) {
        return false;
    }
    
    try {
        path = tokens[0];
        entry.created = std::stoll(tokens[1]);
        entry.last_review = std::stoll(tokens[2]);
        entry.due = std::stoll(tokens[3]);
        entry.difficulty = std::stod(tokens[4]);
        entry.stability = std::stod(tokens[5]);
        entry.reps = std::stoi(tokens[6]);
        entry.lapses = std::stoi(tokens[7]);
        return true;
    } catch (const std::exception&) {
        return false;
    }
}

// Write ReviewPlan to TSV file
inline bool write_review_plan(const std::string& filename, const ReviewPlan& plan) {
    std::ofstream file(filename);
    if (!file.is_open()) {
        return false;
    }
    
    // Write header
    file << "path\tcreated\tlast_review\tdue\tdifficulty\tstability\treps\tlapses\n";
    
    // Write entries
    for (const auto& [path, entry] : plan.entries) {
        file << entry_to_tsv(path, entry) << '\n';
    }
    
    return file.good();
}

// Read ReviewPlan from TSV file
inline bool read_review_plan(const std::string& filename, ReviewPlan& plan) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        return false;
    }
    
    plan.entries.clear();
    
    std::string line;
    // Skip header line
    if (!std::getline(file, line)) {
        return false;
    }
    
    // Read entries
    int line_number = 1;
    while (std::getline(file, line)) {
        line_number++;
        
        // Skip empty lines
        if (line.empty() || line.find_first_not_of(" \t\r\n") == std::string::npos) {
            continue;
        }
        
        std::string path;
        ReviewEntry entry;
        
        if (parse_tsv_line(line, path, entry)) {
            plan.entries[path] = entry;
        }
        // Silently skip malformed lines to handle partial corruption
    }
    
    return true;
}

} // namespace tsv

// JSON file I/O utilities
namespace json_io {

// Write JSON to file
template<typename T>
inline bool write_json(const std::string& filename, const T& data) {
    try {
        nlohmann::json j = data;
        std::ofstream file(filename);
        if (!file.is_open()) {
            return false;
        }
        file << j.dump(2);  // Pretty print with 2-space indent
        return file.good();
    } catch (const std::exception&) {
        return false;
    }
}

// Read JSON from file
template<typename T>
inline bool read_json(const std::string& filename, T& data) {
    try {
        std::ifstream file(filename);
        if (!file.is_open()) {
            return false;
        }
        
        nlohmann::json j;
        file >> j;
        data = j.get<T>();
        return true;
    } catch (const std::exception&) {
        return false;
    }
}

} // namespace json_io
