#pragma once

#include "models.h"
#include <filesystem>

namespace fs = std::filesystem;

// Interface for session state repository
class ISessionStateRepository {
public:
    virtual ~ISessionStateRepository() = default;
    virtual SessionState Load(const fs::path& file) = 0;
    virtual void Save(const fs::path& file, const SessionState& state) = 0;
};

// JSON-based session state repository
class SessionStateRepository : public ISessionStateRepository {
public:
    SessionState Load(const fs::path& file) override;
    void Save(const fs::path& file, const SessionState& state) override;
};
