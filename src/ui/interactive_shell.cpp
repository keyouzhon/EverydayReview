#include "ui/interactive_shell.h"
#include <iostream>
#include <sstream>
#include <algorithm>
#include <cctype>

#ifdef _WIN32
#include <windows.h>
#endif

InteractiveShell::InteractiveShell(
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
)
    : console_(console)
    , scheduler_(scheduler)
    , session_manager_(session_manager)
    , stats_calculator_(stats_calculator)
    , plan_repo_(plan_repo)
    , session_repo_(session_repo)
    , table_renderer_(table_renderer)
    , stats_display_(stats_display)
    , notes_dir_(notes_dir)
    , data_dir_(data_dir)
    , plan_file_(data_dir / "review_plan.tsv")
    , session_dir_(data_dir / "sessions")
    , running_(false)
{
}

void InteractiveShell::Run() {
    console_->Initialize();
    ShowWelcome();
    LoadData();
    
    running_ = true;
    
    while (running_) {
        try {
            std::string input = console_->ReadLine("review> ");
            
            // Trim whitespace
            input.erase(0, input.find_first_not_of(" \t\r\n"));
            input.erase(input.find_last_not_of(" \t\r\n") + 1);
            
            if (input.empty()) {
                continue;
            }
            
            ExecuteCommand(input);
        } catch (const std::exception& e) {
            console_->Print("Error: ", ConsoleColor::Red);
            console_->Print(std::string(e.what()) + "\n", ConsoleColor::Reset);
        }
    }
}

void InteractiveShell::ExecuteCommand(const std::string& command) {
    auto tokens = ParseCommand(command);
    if (tokens.empty()) {
        return;
    }
    
    const auto& cmd = tokens[0];
    
    // Convert to lowercase for case-insensitive comparison
    std::string cmd_lower = cmd;
    std::transform(cmd_lower.begin(), cmd_lower.end(), cmd_lower.begin(),
                   [](unsigned char c) { return std::tolower(c); });
    
    if (cmd_lower == "exit" || cmd_lower == "quit" || cmd_lower == "q") {
        SaveAndExit();
    } else if (cmd_lower == "help" || cmd_lower == "?" || cmd_lower == "h") {
        ShowHelp();
    } else if (cmd_lower == "list" || cmd_lower == "ls" || cmd_lower == "l") {
        ShowDueNotes();
    } else if (cmd_lower == "mark" || cmd_lower == "m") {
        MarkNote(tokens);
    } else if (cmd_lower == "stats" || cmd_lower == "statistics" || cmd_lower == "s") {
        ShowStatistics();
    } else if (cmd_lower == "scan") {
        ScanFiles();
    } else {
        console_->Print("Unknown command: ", ConsoleColor::Red);
        console_->Print(cmd + "\n", ConsoleColor::Reset);
        console_->Print("Type 'help' or '?' to see available commands.\n", ConsoleColor::Gray);
    }
}

void InteractiveShell::ShowWelcome() {
    console_->Print("\n", ConsoleColor::Reset);
    console_->Print("+-----------------------------------------------------------+\n", ConsoleColor::Cyan);
    console_->Print("|                                                           |\n", ConsoleColor::Cyan);
    console_->Print("|            ", ConsoleColor::Cyan);
    console_->Print("Note Review System", ConsoleColor::Bold);
    console_->Print("                         |\n", ConsoleColor::Cyan);
    console_->Print("|                                                           |\n", ConsoleColor::Cyan);
    console_->Print("|          ", ConsoleColor::Cyan);
    console_->Print("Cross-Platform Spaced Repetition Tool", ConsoleColor::White);
    console_->Print("         |\n", ConsoleColor::Cyan);
    console_->Print("|                                                           |\n", ConsoleColor::Cyan);
    console_->Print("+-----------------------------------------------------------+\n", ConsoleColor::Cyan);
    console_->Print("\n", ConsoleColor::Reset);
    console_->Print("Type 'help' or '?' for available commands.\n", ConsoleColor::Gray);
    console_->Print("\n", ConsoleColor::Reset);
}

void InteractiveShell::ShowHelp() {
    console_->Print("\n", ConsoleColor::Reset);
    console_->Print("Available Commands:\n", ConsoleColor::Bold);
    console_->Print("\n", ConsoleColor::Reset);
    
    console_->Print("  list, ls, l", ConsoleColor::Cyan);
    console_->Print("           - Show all notes due for review\n", ConsoleColor::Reset);
    
    console_->Print("  mark, m", ConsoleColor::Cyan);
    console_->Print(" <index> <rating> - Mark a note as reviewed\n", ConsoleColor::Reset);
    console_->Print("                         Ratings: again, hard, good, easy\n", ConsoleColor::Gray);
    console_->Print("                         Example: mark 1 good\n", ConsoleColor::Gray);
    
    console_->Print("  stats, s", ConsoleColor::Cyan);
    console_->Print("              - Show review statistics and forecast\n", ConsoleColor::Reset);
    
    console_->Print("  scan", ConsoleColor::Cyan);
    console_->Print("                  - Manually scan for new markdown files\n", ConsoleColor::Reset);
    
    console_->Print("  help, ?, h", ConsoleColor::Cyan);
    console_->Print("            - Show this help message\n", ConsoleColor::Reset);
    
    console_->Print("  exit, quit, q", ConsoleColor::Cyan);
    console_->Print("         - Save and exit the program\n", ConsoleColor::Reset);
    
    console_->Print("\n", ConsoleColor::Reset);
}

void InteractiveShell::ShowDueNotes() {
    std::time_t now = std::time(nullptr);
    auto due_items = scheduler_->GetDueItems(plan_, now);
    
    // Filter out notes already reviewed in this session
    std::vector<DueItem> filtered_items;
    for (const auto& item : due_items) {
        auto it = std::find(session_.reviewed_today.begin(), 
                           session_.reviewed_today.end(), 
                           item.relative_path);
        if (it == session_.reviewed_today.end()) {
            filtered_items.push_back(item);
        }
    }
    
    if (filtered_items.empty()) {
        console_->Print("\n", ConsoleColor::Reset);
        console_->Print("🎉 ", ConsoleColor::Green);
        console_->Print("No notes due for review! Great job!\n", ConsoleColor::Green);
        console_->Print("\n", ConsoleColor::Reset);
        return;
    }
    
    console_->Print("\n", ConsoleColor::Reset);
    console_->Print("Notes due for review: ", ConsoleColor::Bold);
    console_->Print(std::to_string(filtered_items.size()) + "\n", ConsoleColor::Cyan);
    console_->Print("\n", ConsoleColor::Reset);
    
    table_renderer_->RenderDueItems(filtered_items);
    
    console_->Print("\n", ConsoleColor::Reset);
    console_->Print("Use 'mark <index> <rating>' to mark a note as reviewed.\n", ConsoleColor::Gray);
    console_->Print("Ratings: again, hard, good, easy\n", ConsoleColor::Gray);
    console_->Print("\n", ConsoleColor::Reset);
}

void InteractiveShell::MarkNote(const std::vector<std::string>& args) {
    if (args.size() < 3) {
        console_->Print("Usage: mark <index> <rating>\n", ConsoleColor::Red);
        console_->Print("Ratings: again, hard, good, easy\n", ConsoleColor::Gray);
        console_->Print("Example: mark 1 good\n", ConsoleColor::Gray);
        return;
    }
    
    // Parse index
    int index;
    try {
        index = std::stoi(args[1]);
    } catch (...) {
        console_->Print("Invalid index: ", ConsoleColor::Red);
        console_->Print(args[1] + "\n", ConsoleColor::Reset);
        return;
    }
    
    // Parse rating
    ReviewRating rating;
    try {
        rating = ParseRating(args[2]);
    } catch (const std::exception& e) {
        console_->Print("Invalid rating: ", ConsoleColor::Red);
        console_->Print(args[2] + "\n", ConsoleColor::Reset);
        console_->Print("Valid ratings: again, hard, good, easy\n", ConsoleColor::Gray);
        return;
    }
    
    // Get due items (filtered by session)
    std::time_t now = std::time(nullptr);
    auto due_items = scheduler_->GetDueItems(plan_, now);
    
    std::vector<DueItem> filtered_items;
    for (const auto& item : due_items) {
        auto it = std::find(session_.reviewed_today.begin(), 
                           session_.reviewed_today.end(), 
                           item.relative_path);
        if (it == session_.reviewed_today.end()) {
            filtered_items.push_back(item);
        }
    }
    
    // Validate index
    if (index < 1 || index > static_cast<int>(filtered_items.size())) {
        console_->Print("Index out of range: ", ConsoleColor::Red);
        console_->Print(std::to_string(index) + "\n", ConsoleColor::Reset);
        console_->Print("Valid range: 1-" + std::to_string(filtered_items.size()) + "\n", ConsoleColor::Gray);
        return;
    }
    
    // Get the note path
    const auto& note_path = filtered_items[index - 1].relative_path;
    
    // Check if note exists in plan
    if (plan_.entries.find(note_path) == plan_.entries.end()) {
        console_->Print("Note not found in review plan: ", ConsoleColor::Red);
        console_->Print(note_path + "\n", ConsoleColor::Reset);
        return;
    }
    
    // Update both session and plan
    session_manager_->SyncWithReviewPlan(session_, plan_, note_path, rating, now);
    
    // Save changes
    SaveData();
    
    console_->Print("\n", ConsoleColor::Reset);
    console_->Print("✓ ", ConsoleColor::Green);
    console_->Print("Marked note as ", ConsoleColor::Reset);
    console_->Print(RatingToString(rating), ConsoleColor::Cyan);
    console_->Print(": ", ConsoleColor::Reset);
    console_->Print(note_path + "\n", ConsoleColor::White);
    console_->Print("\n", ConsoleColor::Reset);
}

void InteractiveShell::ShowStatistics() {
    StatisticsData stats;
    stats.consecutive_days = stats_calculator_->CalculateStreak(session_);
    stats.total_reviews = stats_calculator_->CalculateTotalReviews(plan_);
    stats.retention_rate = stats_calculator_->CalculateRetentionRate(plan_);
    stats.future_pressure = stats_calculator_->GetReviewPressure(plan_, 7);
    
    console_->Print("\n", ConsoleColor::Reset);
    stats_display_->RenderStatistics(stats);
    console_->Print("\n", ConsoleColor::Reset);
}

void InteractiveShell::ScanFiles() {
    console_->Print("\n", ConsoleColor::Reset);
    console_->Print("Scanning for markdown files...\n", ConsoleColor::Cyan);
    
    auto files = FileDiscovery::DiscoverMarkdownFiles(notes_dir_);
    int new_count = 0;
    
    for (const auto& file : files) {
        auto relative = PathToUtf8(fs::relative(file, notes_dir_));
        
        // Check if already in plan
        if (plan_.entries.find(relative) == plan_.entries.end()) {
            // Add new entry with default parameters
            ReviewEntry entry;
            entry.created = std::time(nullptr);
            entry.last_review = entry.created;
            entry.due = entry.created;
            entry.difficulty = 5.0;
            entry.stability = 2.5;
            entry.reps = 0;
            entry.lapses = 0;
            
            plan_.entries[relative] = entry;
            new_count++;
        }
    }
    
    if (new_count > 0) {
        SaveData();
        console_->Print("✓ ", ConsoleColor::Green);
        console_->Print("Added ", ConsoleColor::Reset);
        console_->Print(std::to_string(new_count), ConsoleColor::Cyan);
        console_->Print(" new file(s) to review plan.\n", ConsoleColor::Reset);
    } else {
        console_->Print("No new files found.\n", ConsoleColor::Gray);
    }
    
    console_->Print("\n", ConsoleColor::Reset);
}

void InteractiveShell::SaveAndExit() {
    console_->Print("\n", ConsoleColor::Reset);
    console_->Print("Saving state...\n", ConsoleColor::Cyan);
    
    SaveData();
    
    console_->Print("✓ ", ConsoleColor::Green);
    console_->Print("State saved successfully.\n", ConsoleColor::Reset);
    console_->Print("\n", ConsoleColor::Reset);
    console_->Print("Goodbye! 👋\n", ConsoleColor::Bold);
    console_->Print("\n", ConsoleColor::Reset);
    
    running_ = false;
}

std::vector<std::string> InteractiveShell::ParseCommand(const std::string& command) {
    std::vector<std::string> tokens;
    std::istringstream iss(command);
    std::string token;
    
    while (iss >> token) {
        tokens.push_back(token);
    }
    
    return tokens;
}

ReviewRating InteractiveShell::ParseRating(const std::string& rating_str) {
    std::string lower = rating_str;
    std::transform(lower.begin(), lower.end(), lower.begin(),
                   [](unsigned char c) { return std::tolower(c); });
    
    if (lower == "again" || lower == "a" || lower == "1") {
        return ReviewRating::Again;
    } else if (lower == "hard" || lower == "h" || lower == "2") {
        return ReviewRating::Hard;
    } else if (lower == "good" || lower == "g" || lower == "3") {
        return ReviewRating::Good;
    } else if (lower == "easy" || lower == "e" || lower == "4") {
        return ReviewRating::Easy;
    } else {
        throw std::invalid_argument("Invalid rating: " + rating_str);
    }
}

std::string InteractiveShell::RatingToString(ReviewRating rating) {
    switch (rating) {
        case ReviewRating::Again: return "again";
        case ReviewRating::Hard: return "hard";
        case ReviewRating::Good: return "good";
        case ReviewRating::Easy: return "easy";
        default: return "unknown";
    }
}

void InteractiveShell::LoadData() {
    // Create data directory if it doesn't exist
    if (!fs::exists(data_dir_)) {
        fs::create_directories(data_dir_);
    }
    
    // Load or create review plan
    if (fs::exists(plan_file_)) {
        try {
            plan_ = plan_repo_->Load(plan_file_);
        } catch (const std::exception& e) {
            console_->Print("Warning: Failed to load review plan: ", ConsoleColor::Yellow);
            console_->Print(std::string(e.what()) + "\n", ConsoleColor::Reset);
            console_->Print("Creating new review plan.\n", ConsoleColor::Gray);
            plan_ = ReviewPlan();
        }
    } else {
        plan_ = ReviewPlan();
    }
    
    // Load or create session state
    if (!fs::exists(session_dir_)) {
        fs::create_directories(session_dir_);
    }
    
    try {
        session_ = session_manager_->LoadOrCreateSession(session_dir_);
    } catch (const std::exception& e) {
        console_->Print("Warning: Failed to load session: ", ConsoleColor::Yellow);
        console_->Print(std::string(e.what()) + "\n", ConsoleColor::Reset);
        console_->Print("Creating new session.\n", ConsoleColor::Gray);
        session_ = SessionState();
        session_.session_start = std::time(nullptr);
    }
    
    // Auto-scan for new files on startup
    auto files = FileDiscovery::DiscoverMarkdownFiles(notes_dir_);
    int new_count = 0;
    
    for (const auto& file : files) {
        auto relative = PathToUtf8(fs::relative(file, notes_dir_));
        
        if (plan_.entries.find(relative) == plan_.entries.end()) {
            ReviewEntry entry;
            entry.created = std::time(nullptr);
            entry.last_review = entry.created;
            entry.due = entry.created;
            entry.difficulty = 5.0;
            entry.stability = 2.5;
            entry.reps = 0;
            entry.lapses = 0;
            
            plan_.entries[relative] = entry;
            new_count++;
        }
    }
    
    if (new_count > 0) {
        console_->Print("Found ", ConsoleColor::Gray);
        console_->Print(std::to_string(new_count), ConsoleColor::Cyan);
        console_->Print(" new file(s).\n", ConsoleColor::Gray);
    }
}

void InteractiveShell::SaveData() {
    // Save review plan
    plan_repo_->Save(plan_file_, plan_);
    
    // Save session state
    session_.last_update = std::time(nullptr);
    session_manager_->SaveSession(session_dir_, session_);
}

std::string InteractiveShell::PathToUtf8(const fs::path& path) {
#ifdef _WIN32
    // On Windows, convert from wide string to UTF-8
    auto wide_str = path.wstring();
    if (wide_str.empty()) {
        return "";
    }
    
    int size_needed = WideCharToMultiByte(CP_UTF8, 0, wide_str.c_str(), 
                                          (int)wide_str.length(), nullptr, 0, nullptr, nullptr);
    if (size_needed > 0) {
        std::string utf8_str(size_needed, 0);
        WideCharToMultiByte(CP_UTF8, 0, wide_str.c_str(), (int)wide_str.length(), 
                           &utf8_str[0], size_needed, nullptr, nullptr);
        return utf8_str;
    }
#endif
    return path.string();
}
