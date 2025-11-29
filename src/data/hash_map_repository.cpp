#include "data/hash_map_repository.h"
#include "serialization.h"
#include <stdexcept>

ContentHashMap HashMapRepository::Load(const fs::path& file) {
    ContentHashMap map;
    
    // Use the JSON utilities from serialization.h
    if (!json_io::read_json(file.string(), map)) {
        // If file doesn't exist or is corrupted, return empty map
        // This is not an error condition - caller will handle initialization
        return map;
    }
    
    return map;
}

void HashMapRepository::Save(const fs::path& file, const ContentHashMap& map) {
    // Use the JSON utilities from serialization.h
    if (!json_io::write_json(file.string(), map)) {
        throw std::runtime_error("Failed to save content hash map: " + file.string());
    }
}
