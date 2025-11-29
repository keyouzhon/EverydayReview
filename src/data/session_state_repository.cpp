#include "data/session_state_repository.h"
#include "serialization.h"
#include <stdexcept>

SessionState SessionStateRepository::Load(const fs::path& file) {
    SessionState state;
    
    // Use the JSON utilities from serialization.h
    if (!json_io::read_json(file.string(), state)) {
        // If file doesn't exist or is corrupted, return empty state
        // This is not an error condition - caller will handle initialization
        return state;
    }
    
    return state;
}

void SessionStateRepository::Save(const fs::path& file, const SessionState& state) {
    // Use the JSON utilities from serialization.h
    if (!json_io::write_json(file.string(), state)) {
        throw std::runtime_error("Failed to save session state: " + file.string());
    }
}
