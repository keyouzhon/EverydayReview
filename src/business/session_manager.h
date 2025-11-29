#pragma once

#include "models.h"
#include <filesystem>
#include <memory>

namespace fs = std::filesystem;

// Forward declarations
class IReviewPlanRepository;

// Interface for session manager
class ISessionManager {
public:
    virtual ~ISessionManager() = default;
    
    // Load existing session for today or create a new one
    virtual SessionState LoadOrCreateSession(const fs::path& session_dir) = 0;
    
    // Save session state to disk
    virtual void SaveSession(const fs::path& session_dir, const SessionState& state) = 0;
    
    // Update session progress when a note is reviewed
    virtual void UpdateProgress(SessionState& state, const std::string& path, ReviewRating rating) = 0;
    
    // Synchronize session state with review plan (update both)
    virtual void SyncWithReviewPlan(SessionState& state, ReviewPlan& plan, 
                                   const std::string& path, ReviewRating rating,
                                   std::time_t now) = 0;
};

// Session manager implementation
class SessionManager : public ISessionManager {
public:
    SessionState LoadOrCreateSession(const fs::path& session_dir) override;
    void SaveSession(const fs::path& session_dir, const SessionState& state) override;
    void UpdateProgress(SessionState& state, const std::string& path, ReviewRating rating) override;
    void SyncWithReviewPlan(SessionState& state, ReviewPlan& plan, 
                           const std::string& path, ReviewRating rating,
                           std::time_t now) override;
};
