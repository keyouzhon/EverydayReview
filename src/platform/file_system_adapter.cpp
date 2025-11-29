#include "platform/file_system_adapter.h"
#include <fstream>
#include <sstream>
#include <stdexcept>

#ifdef _WIN32
#include <windows.h>
#else
#include <sys/stat.h>
#endif

std::time_t FileSystemAdapter::GetCreationTime(const fs::path& path) {
#ifdef _WIN32
    return GetCreationTimeWindows(path);
#else
    return GetCreationTimeLinux(path);
#endif
}

#ifdef _WIN32
std::time_t FileSystemAdapter::GetCreationTimeWindows(const fs::path& path) {
    HANDLE handle = CreateFileW(
        path.c_str(),
        GENERIC_READ,
        FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
        nullptr,
        OPEN_EXISTING,
        FILE_ATTRIBUTE_NORMAL,
        nullptr
    );

    if (handle == INVALID_HANDLE_VALUE) {
        throw std::runtime_error("Failed to open file: " + path.string());
    }

    FILETIME creation_time{};
    if (!GetFileTime(handle, &creation_time, nullptr, nullptr)) {
        CloseHandle(handle);
        throw std::runtime_error("Failed to get file time: " + path.string());
    }

    CloseHandle(handle);

    // Convert FILETIME to time_t
    ULARGE_INTEGER ull{};
    ull.LowPart = creation_time.dwLowDateTime;
    ull.HighPart = creation_time.dwHighDateTime;
    constexpr unsigned long long kEpochDifference = 11644473600ULL;
    constexpr unsigned long long kHundredsNanoSeconds = 10000000ULL;
    return static_cast<std::time_t>((ull.QuadPart / kHundredsNanoSeconds) - kEpochDifference);
}
#else
std::time_t FileSystemAdapter::GetCreationTimeLinux(const fs::path& path) {
    struct stat st;
    if (stat(path.c_str(), &st) != 0) {
        throw std::runtime_error("Failed to get file stats: " + path.string());
    }
    // Linux uses st_ctime (inode change time) as approximation
    return st.st_ctime;
}
#endif

bool FileSystemAdapter::FileExists(const fs::path& path) {
    return fs::exists(path);
}

std::vector<fs::path> FileSystemAdapter::DiscoverMarkdownFiles(const fs::path& root) {
    std::vector<fs::path> files;
    
    if (!fs::exists(root) || !fs::is_directory(root)) {
        return files;
    }

    for (const auto& entry : fs::recursive_directory_iterator(root)) {
        if (entry.is_regular_file() && entry.path().extension() == ".md") {
            files.push_back(entry.path());
        }
    }

    return files;
}

std::string FileSystemAdapter::ReadFile(const fs::path& path) {
    std::ifstream file(path, std::ios::binary);
    if (!file.is_open()) {
        throw std::runtime_error("Failed to open file: " + path.string());
    }

    std::ostringstream ss;
    ss << file.rdbuf();
    return ss.str();
}
