#pragma once

#include "models.h"
#include "platform/console_adapter.h"
#include "business/review_scheduler.h"
#include "business/session_manager.h"
#include "business/statistics_calculator.h"
#include "data/review_plan_repository.h"
#include "data/session_state_repository.h"
#include "data/file_discovery.h"
#include "ui/table_renderer.h"
#include "ui/statistics_display.h"
#include <string>
#include <vector>
#include <memory>
#include <filesystem>

namespace fs = std::filesystem;

// Interface for interactive shell
class IInteractiveShell {
public:
    virtual ~IInteractiveShell() = default;
    virtual void Run() = 0;
    virtual void ExecuteCommand(const std::string& command) = 0;
};

// Interactive shell implementation
class InteractiveShell : public IInteractiveShell {
public:
    InteractiveShell(
        std::shared_ptr<IConsoleAdapter> console,
        std::shared_ptr<IReviewScheduler> scheduler,
        std::shared_ptr<ISessionManager> session_manager,
        std::shared_ptr<IStatisticsCalculator> stats_calculator,
        std::shared_ptr<IReviewPlanRepository> plan_repo,
        std::shared_ptr<ISessionStateRepository> session_repo,
        std::shared_ptr<ITableRenderer> table_renderer,
        std::shared_ptr<IStatisticsDisplay> stats_display,
        const fs::path& notes_dir,
        const fs::path& data_dir
    );

    void Run() override;
    void ExecuteCommand(const std::string& command) override;

private:
    std::shared_ptr<IConsoleAdapter> console_;
    std::shared_ptr<IReviewScheduler> scheduler_;
    std::shared_ptr<ISessionManager> session_manager_;
    std::shared_ptr<IStatisticsCalculator> stats_calculator_;
    std::shared_ptr<IReviewPlanRepository> plan_repo_;
    std::shared_ptr<ISessionStateRepository> session_repo_;
    std::shared_ptr<ITableRenderer> table_renderer_;
    std::shared_ptr<IStatisticsDisplay> stats_display_;
    
    fs::path notes_dir_;
    fs::path data_dir_;
    fs::path plan_file_;
    fs::path session_dir_;
    
    ReviewPlan plan_;
    SessionState session_;
    bool running_;
    
    // Command handlers
    void ShowWelcome();
    void ShowHelp();
    void ShowDueNotes();
    void MarkNote(const std::vector<std::string>& args);
    void ShowStatistics();
    void ScanFiles();
    void SaveAndExit();
    
    // Utility functions
    std::vector<std::string> ParseCommand(const std::string& command);
    ReviewRating ParseRating(const std::string& rating_str);
    std::string RatingToString(ReviewRating rating);
    void LoadData();
    void SaveData();
    std::string PathToUtf8(const fs::path& path);
};
