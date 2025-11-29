#include "data/file_discovery.h"
#include <algorithm>

// Helper function to check if a path component should be skipped
static bool should_skip_directory(const fs::path& path) {
    const auto& filename = path.filename().string();
    if (filename.empty()) {
        return false;
    }
    
    // Check for dot-prefixed directories (Unix-style hidden)
    if (filename[0] == '.') {
        return true;
    }
    
    // Check for common directories to skip
    if (filename == "node_modules" || 
        filename == ".git" || 
        filename == "build" ||
        filename == "bin" ||
        filename == "obj" ||
        filename == "Debug" ||
        filename == "Release" ||
        filename == "target" ||
        filename == "__pycache__") {
        return true;
    }
    
    return false;
}

// Helper function to check if any parent in the path should be skipped
static bool has_skipped_parent(const fs::path& path, const fs::path& root) {
    fs::path current = path.parent_path();
    
    while (current != root && !current.empty()) {
        if (should_skip_directory(current)) {
            return true;
        }
        current = current.parent_path();
    }
    
    return false;
}

std::vector<fs::path> FileDiscovery::DiscoverMarkdownFiles(const fs::path& root) {
    std::vector<fs::path> files;
    
    if (!fs::exists(root) || !fs::is_directory(root)) {
        return files;
    }

    try {
        // Use recursive_directory_iterator with error handling
        for (const auto& entry : fs::recursive_directory_iterator(
            root, 
            fs::directory_options::skip_permission_denied)) {
            
            // Skip directories that should be ignored
            if (entry.is_directory() && should_skip_directory(entry.path())) {
                continue;
            }
            
            // Check if it's a regular file with .md extension
            if (entry.is_regular_file() && entry.path().extension() == ".md") {
                // Skip files in directories that should be skipped
                if (!has_skipped_parent(entry.path(), root)) {
                    files.push_back(entry.path());
                }
            }
        }
    } catch (const fs::filesystem_error&) {
        // If we encounter filesystem errors, return what we've found so far
        // This handles cases like permission denied on subdirectories
    }

    // Sort files for consistent ordering
    std::sort(files.begin(), files.end());

    return files;
}
