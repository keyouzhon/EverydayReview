#pragma once

#include <filesystem>
#include <vector>

namespace fs = std::filesystem;

// File discovery utilities
class FileDiscovery {
public:
    static std::vector<fs::path> DiscoverMarkdownFiles(const fs::path& root);
};
