#include "models.h"
#include "platform/console_adapter.h"
#include "platform/file_system_adapter.h"
#include "business/review_scheduler.h"
#include "business/session_manager.h"
#include "business/content_hash_manager.h"
#include "business/statistics_calculator.h"
#include "data/review_plan_repository.h"
#include "data/session_state_repository.h"
#include "data/hash_map_repository.h"
#include "data/file_discovery.h"
#include "ui/interactive_shell.h"
#include "ui/table_renderer.h"
#include "ui/statistics_display.h"
#include <iostream>
#include <memory>
#include <filesystem>
#include <cstdlib>
#include <csignal>

namespace fs = std::filesystem;

// Global flag for graceful shutdown
static volatile bool g_shutdown_requested = false;

// Signal handler for graceful shutdown
void SignalHandler(int signal) {
    if (signal == SIGINT || signal == SIGTERM) {
        g_shutdown_requested = true;
        std::cout << "\n\nShutdown requested. Saving state...\n";
    }
}

// Application class that manages the entire system
class Application {
public:
    Application() : initialized_(false) {}
    
    // Initialize all components with dependency injection
    bool Initialize(const fs::path& notes_dir, const fs::path& data_dir) {
        try {
            notes_dir_ = notes_dir;
            data_dir_ = data_dir;
            
            // Create data directory if it doesn't exist
            if (!fs::exists(data_dir_)) {
                fs::create_directories(data_dir_);
            }
            
            // Initialize platform adapters
            console_ = std::make_shared<ConsoleAdapter>();
            file_system_ = std::make_shared<FileSystemAdapter>();
            
            // Initialize data repositories
            plan_repo_ = std::make_shared<ReviewPlanRepository>();
            session_repo_ = std::make_shared<SessionStateRepository>();
            hash_repo_ = std::make_shared<HashMapRepository>();
            
            // Initialize business logic components with default FSRS parameters
            FsrsParams fsrs_params;
            fsrs_params.request_retention = 0.9;
            fsrs_params.init_difficulty = 5.0;
            fsrs_params.min_difficulty = 1.0;
            fsrs_params.max_difficulty = 10.0;
            fsrs_params.init_stability_again = 0.5;
            fsrs_params.init_stability_hard = 1.2;
            fsrs_params.init_stability_good = 2.5;
            fsrs_params.init_stability_easy = 3.5;
            fsrs_params.hard_factor = 0.8;
            fsrs_params.good_factor = 1.2;
            fsrs_params.easy_factor = 1.6;
            fsrs_params.easy_bonus = 0.8;
            fsrs_params.difficulty_slope = 0.15;
            
            scheduler_ = std::make_shared<ReviewScheduler>(fsrs_params);
            session_manager_ = std::make_shared<SessionManager>();
            hash_manager_ = std::make_shared<ContentHashManager>();
            stats_calculator_ = std::make_shared<StatisticsCalculator>();
            
            // Initialize UI components
            table_renderer_ = std::make_shared<TableRenderer>(console_);
            stats_display_ = std::make_shared<StatisticsDisplay>(console_);
            
            // Initialize interactive shell
            shell_ = std::make_shared<InteractiveShell>(
                console_,
                scheduler_,
                session_manager_,
                stats_calculator_,
                plan_repo_,
                session_repo_,
                table_renderer_,
                stats_display_,
                notes_dir_,
                data_dir_
            );
            
            initialized_ = true;
            return true;
            
        } catch (const std::exception& ex) {
            std::cerr << "Initialization error: " << ex.what() << "\n";
            return false;
        }
    }
    
    // Run the application
    int Run() {
        if (!initialized_) {
            std::cerr << "Application not initialized\n";
            return 1;
        }
        
        try {
            // Display startup banner
            console_->Print("+------------------------------------------------------------+\n", ConsoleColor::Cyan);
            console_->Print("|     Note Review System - Cross-Platform Edition           |\n", ConsoleColor::Cyan);
            console_->Print("|     Modular Architecture with FSRS Algorithm              |\n", ConsoleColor::Cyan);
            console_->Print("+------------------------------------------------------------+\n", ConsoleColor::Cyan);
            console_->Print("\n");
            
            // Log initialization
            LogInfo("System initialized successfully");
            LogInfo("Notes directory: " + notes_dir_.string());
            LogInfo("Data directory: " + data_dir_.string());
            
            // Perform initial scan if needed
            PerformInitialScan();
            
            // Run interactive shell
            shell_->Run();
            
            // Graceful shutdown
            LogInfo("Shutting down gracefully...");
            return 0;
            
        } catch (const std::exception& ex) {
            LogError("Runtime error: " + std::string(ex.what()));
            return 1;
        }
    }
    
    // Graceful shutdown
    void Shutdown() {
        try {
            if (initialized_) {
                LogInfo("Performing graceful shutdown...");
                // Shell handles its own state saving in SaveAndExit
                LogInfo("Shutdown complete");
            }
        } catch (const std::exception& ex) {
            std::cerr << "Error during shutdown: " << ex.what() << "\n";
        }
    }
    
private:
    // Component instances
    std::shared_ptr<IConsoleAdapter> console_;
    std::shared_ptr<IFileSystemAdapter> file_system_;
    std::shared_ptr<IReviewPlanRepository> plan_repo_;
    std::shared_ptr<ISessionStateRepository> session_repo_;
    std::shared_ptr<IHashMapRepository> hash_repo_;
    std::shared_ptr<IReviewScheduler> scheduler_;
    std::shared_ptr<ISessionManager> session_manager_;
    std::shared_ptr<IContentHashManager> hash_manager_;
    std::shared_ptr<IStatisticsCalculator> stats_calculator_;
    std::shared_ptr<ITableRenderer> table_renderer_;
    std::shared_ptr<IStatisticsDisplay> stats_display_;
    std::shared_ptr<IInteractiveShell> shell_;
    
    // Configuration
    fs::path notes_dir_;
    fs::path data_dir_;
    bool initialized_;
    
    // Perform initial file scan
    void PerformInitialScan() {
        try {
            fs::path plan_file = data_dir_ / "review_plan.tsv";
            
            // Always show what directory we're using
            console_->Print("📁 Scanning directory: ", ConsoleColor::Cyan);
            console_->Print(notes_dir_.string() + "\n", ConsoleColor::White);
            console_->Print("\n", ConsoleColor::Reset);
            
            auto files = FileDiscovery::DiscoverMarkdownFiles(notes_dir_);
            
            if (files.empty()) {
                console_->Print("⚠️  ", ConsoleColor::Yellow);
                console_->Print("No markdown files found in: " + notes_dir_.string() + "\n", ConsoleColor::Yellow);
                console_->Print("   Please add some .md files or use --notes <dir> to specify a different directory.\n", ConsoleColor::Gray);
                console_->Print("\n", ConsoleColor::Reset);
            } else {
                console_->Print("✓ ", ConsoleColor::Green);
                console_->Print("Found " + std::to_string(files.size()) + " markdown file(s)\n", ConsoleColor::Green);
                console_->Print("\n", ConsoleColor::Reset);
            }
        } catch (const std::exception& ex) {
            LogError("Error during initial scan: " + std::string(ex.what()));
        }
    }
    
    // Logging functions
    void LogInfo(const std::string& message) {
        console_->Print("[INFO] " + message + "\n", ConsoleColor::White);
    }
    
    void LogError(const std::string& message) {
        console_->Print("[ERROR] " + message + "\n", ConsoleColor::Red);
    }
};

// Parse command line arguments
struct CommandLineArgs {
    fs::path notes_dir;
    fs::path data_dir;
    bool show_help;
    
    CommandLineArgs() : show_help(false) {}
};

CommandLineArgs ParseCommandLine(int argc, char* argv[]) {
    CommandLineArgs args;
    
    // Default: scan current directory where the .exe is located
    fs::path current = fs::current_path();
    args.notes_dir = current;  // Scan current directory by default
    args.data_dir = current / ".review_data";  // Hidden data directory
    
    // Parse arguments
    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        
        if (arg == "-h" || arg == "--help") {
            args.show_help = true;
        } else if (arg == "-n" || arg == "--notes") {
            if (i + 1 < argc) {
                args.notes_dir = argv[++i];
            }
        } else if (arg == "-d" || arg == "--data") {
            if (i + 1 < argc) {
                args.data_dir = argv[++i];
            }
        }
    }
    
    return args;
}

void ShowUsage(const char* program_name) {
    std::cout << "Usage: " << program_name << " [options]\n\n";
    std::cout << "Description:\n";
    std::cout << "  This program scans the current directory and all subdirectories\n";
    std::cout << "  for markdown (.md) files and manages their review schedule.\n\n";
    std::cout << "Options:\n";
    std::cout << "  -h, --help              Show this help message\n";
    std::cout << "  -n, --notes <dir>       Notes directory (default: current directory)\n";
    std::cout << "  -d, --data <dir>        Data directory (default: ./.review_data)\n";
    std::cout << "\n";
    std::cout << "Example:\n";
    std::cout << "  " << program_name << "                    # Scan current directory\n";
    std::cout << "  " << program_name << " --notes ~/Documents/notes\n";
    std::cout << "\n";
}

int main(int argc, char* argv[]) {
    // Install signal handlers for graceful shutdown
    std::signal(SIGINT, SignalHandler);
    std::signal(SIGTERM, SignalHandler);
    
    try {
        // Parse command line arguments
        CommandLineArgs args = ParseCommandLine(argc, argv);
        
        if (args.show_help) {
            ShowUsage(argv[0]);
            return 0;
        }
        
        // Create and initialize application
        Application app;
        
        if (!app.Initialize(args.notes_dir, args.data_dir)) {
            std::cerr << "Failed to initialize application\n";
            return 1;
        }
        
        // Run application
        int result = app.Run();
        
        // Graceful shutdown
        app.Shutdown();
        
        return result;
        
    } catch (const std::exception& ex) {
        std::cerr << "Fatal error: " << ex.what() << "\n";
        return 1;
    } catch (...) {
        std::cerr << "Unknown fatal error\n";
        return 1;
    }
}
