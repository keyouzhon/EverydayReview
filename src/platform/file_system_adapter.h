#pragma once

#include <filesystem>
#include <string>
#include <vector>
#include <ctime>

namespace fs = std::filesystem;

// Interface for file system operations
class IFileSystemAdapter {
public:
    virtual ~IFileSystemAdapter() = default;
    virtual std::time_t GetCreationTime(const fs::path& path) = 0;
    virtual bool FileExists(const fs::path& path) = 0;
    virtual std::vector<fs::path> DiscoverMarkdownFiles(const fs::path& root) = 0;
    virtual std::string ReadFile(const fs::path& path) = 0;
};

// Cross-platform file system adapter implementation
class FileSystemAdapter : public IFileSystemAdapter {
public:
    std::time_t GetCreationTime(const fs::path& path) override;
    bool FileExists(const fs::path& path) override;
    std::vector<fs::path> DiscoverMarkdownFiles(const fs::path& root) override;
    std::string ReadFile(const fs::path& path) override;

private:
#ifdef _WIN32
    std::time_t GetCreationTimeWindows(const fs::path& path);
#else
    std::time_t GetCreationTimeLinux(const fs::path& path);
#endif
};
