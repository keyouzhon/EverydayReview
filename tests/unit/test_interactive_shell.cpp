#include "ui/interactive_shell.h"
#include "platform/console_adapter.h"
#include "business/review_scheduler.h"
#include "business/session_manager.h"
#include "business/statistics_calculator.h"
#include "data/review_plan_repository.h"
#include "data/session_state_repository.h"
#include "ui/table_renderer.h"
#include "ui/statistics_display.h"
#include <cassert>
#include <iostream>
#include <fstream>
#include <filesystem>
#include <memory>

namespace fs = std::filesystem;

// Mock console adapter for testing
class MockConsoleAdapter : public IConsoleAdapter {
public:
    std::vector<std::string> printed_lines;
    std::vector<std::string> input_queue;
    size_t input_index = 0;
    
    void Initialize() override {}
    
    void Print(const std::string& text, ConsoleColor color = ConsoleColor::Reset) override {
        printed_lines.push_back(text);
    }
    
    int GetCursorX() override { return 0; }
    
    std::string ReadLine(const std::string& prompt) override {
        if (input_index < input_queue.size()) {
            return input_queue[input_index++];
        }
        return "exit";
    }
};

void TestCommandParsing() {
    std::cout << "Testing command parsing..." << std::endl;
    
    // Create temporary test directory
    fs::path test_dir = fs::temp_directory_path() / "test_interactive_shell";
    fs::path notes_dir = test_dir / "notes";
    fs::path data_dir = test_dir / "data";
    
    fs::create_directories(notes_dir);
    fs::create_directories(data_dir);
    
    // Create dependencies
    auto mock_console = std::make_shared<MockConsoleAdapter>();
    auto console = std::make_shared<ConsoleAdapter>();
    auto scheduler = std::make_shared<ReviewScheduler>(FsrsParams());
    auto session_manager = std::make_shared<SessionManager>();
    auto stats_calculator = std::make_shared<StatisticsCalculator>();
    auto plan_repo = std::make_shared<ReviewPlanRepository>();
    auto session_repo = std::make_shared<SessionStateRepository>();
    auto table_renderer = std::make_shared<TableRenderer>(mock_console);
    auto stats_display = std::make_shared<StatisticsDisplay>(mock_console);
    
    // Create shell
    InteractiveShell shell(
        mock_console,
        scheduler,
        session_manager,
        stats_calculator,
        plan_repo,
        session_repo,
        table_renderer,
        stats_display,
        notes_dir,
        data_dir
    );
    
    // Test help command
    mock_console->printed_lines.clear();
    shell.ExecuteCommand("help");
    assert(!mock_console->printed_lines.empty() && "Help command should print output");
    
    // Test list command
    mock_console->printed_lines.clear();
    shell.ExecuteCommand("list");
    assert(!mock_console->printed_lines.empty() && "List command should print output");
    
    // Test stats command
    mock_console->printed_lines.clear();
    shell.ExecuteCommand("stats");
    assert(!mock_console->printed_lines.empty() && "Stats command should print output");
    
    // Test unknown command
    mock_console->printed_lines.clear();
    shell.ExecuteCommand("unknown_command");
    assert(!mock_console->printed_lines.empty() && "Unknown command should print error");
    
    // Cleanup
    fs::remove_all(test_dir);
    
    std::cout << "✓ Command parsing tests passed" << std::endl;
}

void TestShellInitialization() {
    std::cout << "Testing shell initialization..." << std::endl;
    
    // Create temporary test directory
    fs::path test_dir = fs::temp_directory_path() / "test_shell_init";
    fs::path notes_dir = test_dir / "notes";
    fs::path data_dir = test_dir / "data";
    
    fs::create_directories(notes_dir);
    
    // Create dependencies
    auto mock_console = std::make_shared<MockConsoleAdapter>();
    auto scheduler = std::make_shared<ReviewScheduler>(FsrsParams());
    auto session_manager = std::make_shared<SessionManager>();
    auto stats_calculator = std::make_shared<StatisticsCalculator>();
    auto plan_repo = std::make_shared<ReviewPlanRepository>();
    auto session_repo = std::make_shared<SessionStateRepository>();
    auto table_renderer = std::make_shared<TableRenderer>(mock_console);
    auto stats_display = std::make_shared<StatisticsDisplay>(mock_console);
    
    // Queue exit command
    mock_console->input_queue.push_back("exit");
    
    // Create shell
    InteractiveShell shell(
        mock_console,
        scheduler,
        session_manager,
        stats_calculator,
        plan_repo,
        session_repo,
        table_renderer,
        stats_display,
        notes_dir,
        data_dir
    );
    
    // Run shell (should exit immediately)
    shell.Run();
    
    // Verify welcome message was printed
    bool found_welcome = false;
    for (const auto& line : mock_console->printed_lines) {
        if (line.find("Note Review System") != std::string::npos) {
            found_welcome = true;
            break;
        }
    }
    assert(found_welcome && "Welcome message should be displayed");
    
    // Cleanup
    fs::remove_all(test_dir);
    
    std::cout << "✓ Shell initialization tests passed" << std::endl;
}

void TestCaseInsensitiveCommands() {
    std::cout << "Testing case-insensitive commands..." << std::endl;
    
    // Create temporary test directory
    fs::path test_dir = fs::temp_directory_path() / "test_case_insensitive";
    fs::path notes_dir = test_dir / "notes";
    fs::path data_dir = test_dir / "data";
    
    fs::create_directories(notes_dir);
    fs::create_directories(data_dir);
    
    // Create dependencies
    auto mock_console = std::make_shared<MockConsoleAdapter>();
    auto scheduler = std::make_shared<ReviewScheduler>(FsrsParams());
    auto session_manager = std::make_shared<SessionManager>();
    auto stats_calculator = std::make_shared<StatisticsCalculator>();
    auto plan_repo = std::make_shared<ReviewPlanRepository>();
    auto session_repo = std::make_shared<SessionStateRepository>();
    auto table_renderer = std::make_shared<TableRenderer>(mock_console);
    auto stats_display = std::make_shared<StatisticsDisplay>(mock_console);
    
    // Create shell
    InteractiveShell shell(
        mock_console,
        scheduler,
        session_manager,
        stats_calculator,
        plan_repo,
        session_repo,
        table_renderer,
        stats_display,
        notes_dir,
        data_dir
    );
    
    // Test uppercase commands
    mock_console->printed_lines.clear();
    shell.ExecuteCommand("HELP");
    assert(!mock_console->printed_lines.empty() && "Uppercase HELP should work");
    
    mock_console->printed_lines.clear();
    shell.ExecuteCommand("LIST");
    assert(!mock_console->printed_lines.empty() && "Uppercase LIST should work");
    
    mock_console->printed_lines.clear();
    shell.ExecuteCommand("Stats");
    assert(!mock_console->printed_lines.empty() && "Mixed case Stats should work");
    
    // Cleanup
    fs::remove_all(test_dir);
    
    std::cout << "✓ Case-insensitive command tests passed" << std::endl;
}

void TestMarkCommandValidation() {
    std::cout << "Testing mark command validation..." << std::endl;
    
    // Create temporary test directory
    fs::path test_dir = fs::temp_directory_path() / "test_mark_validation";
    fs::path notes_dir = test_dir / "notes";
    fs::path data_dir = test_dir / "data";
    
    fs::create_directories(notes_dir);
    fs::create_directories(data_dir);
    
    // Create dependencies
    auto mock_console = std::make_shared<MockConsoleAdapter>();
    auto scheduler = std::make_shared<ReviewScheduler>(FsrsParams());
    auto session_manager = std::make_shared<SessionManager>();
    auto stats_calculator = std::make_shared<StatisticsCalculator>();
    auto plan_repo = std::make_shared<ReviewPlanRepository>();
    auto session_repo = std::make_shared<SessionStateRepository>();
    auto table_renderer = std::make_shared<TableRenderer>(mock_console);
    auto stats_display = std::make_shared<StatisticsDisplay>(mock_console);
    
    // Create shell
    InteractiveShell shell(
        mock_console,
        scheduler,
        session_manager,
        stats_calculator,
        plan_repo,
        session_repo,
        table_renderer,
        stats_display,
        notes_dir,
        data_dir
    );
    
    // Test mark command with insufficient arguments
    mock_console->printed_lines.clear();
    shell.ExecuteCommand("mark");
    bool found_usage = false;
    for (const auto& line : mock_console->printed_lines) {
        if (line.find("Usage") != std::string::npos) {
            found_usage = true;
            break;
        }
    }
    assert(found_usage && "Mark command without args should show usage");
    
    // Test mark command with invalid index
    mock_console->printed_lines.clear();
    shell.ExecuteCommand("mark abc good");
    bool found_invalid_index = false;
    for (const auto& line : mock_console->printed_lines) {
        if (line.find("Invalid index") != std::string::npos) {
            found_invalid_index = true;
            break;
        }
    }
    assert(found_invalid_index && "Mark command with invalid index should show error");
    
    // Test mark command with invalid rating
    mock_console->printed_lines.clear();
    shell.ExecuteCommand("mark 1 invalid_rating");
    bool found_invalid_rating = false;
    for (const auto& line : mock_console->printed_lines) {
        if (line.find("Invalid rating") != std::string::npos) {
            found_invalid_rating = true;
            break;
        }
    }
    assert(found_invalid_rating && "Mark command with invalid rating should show error");
    
    // Test mark command with out of range index
    mock_console->printed_lines.clear();
    shell.ExecuteCommand("mark 999 good");
    bool found_out_of_range = false;
    for (const auto& line : mock_console->printed_lines) {
        if (line.find("out of range") != std::string::npos || 
            line.find("Index out of range") != std::string::npos) {
            found_out_of_range = true;
            break;
        }
    }
    assert(found_out_of_range && "Mark command with out of range index should show error");
    
    // Cleanup
    fs::remove_all(test_dir);
    
    std::cout << "✓ Mark command validation tests passed" << std::endl;
}

void TestScanCommand() {
    std::cout << "Testing scan command..." << std::endl;
    
    // Create temporary test directory
    fs::path test_dir = fs::temp_directory_path() / "test_scan_command";
    fs::path notes_dir = test_dir / "notes";
    fs::path data_dir = test_dir / "data";
    
    fs::create_directories(notes_dir);
    fs::create_directories(data_dir);
    
    // Create a test markdown file
    std::ofstream test_file(notes_dir / "test_note.md");
    test_file << "# Test Note\n\nThis is a test note.";
    test_file.close();
    
    // Create dependencies
    auto mock_console = std::make_shared<MockConsoleAdapter>();
    auto scheduler = std::make_shared<ReviewScheduler>(FsrsParams());
    auto session_manager = std::make_shared<SessionManager>();
    auto stats_calculator = std::make_shared<StatisticsCalculator>();
    auto plan_repo = std::make_shared<ReviewPlanRepository>();
    auto session_repo = std::make_shared<SessionStateRepository>();
    auto table_renderer = std::make_shared<TableRenderer>(mock_console);
    auto stats_display = std::make_shared<StatisticsDisplay>(mock_console);
    
    // Create shell
    InteractiveShell shell(
        mock_console,
        scheduler,
        session_manager,
        stats_calculator,
        plan_repo,
        session_repo,
        table_renderer,
        stats_display,
        notes_dir,
        data_dir
    );
    
    // Test scan command
    mock_console->printed_lines.clear();
    shell.ExecuteCommand("scan");
    
    bool found_scanning = false;
    for (const auto& line : mock_console->printed_lines) {
        if (line.find("Scanning") != std::string::npos || 
            line.find("Added") != std::string::npos ||
            line.find("new file") != std::string::npos) {
            found_scanning = true;
            break;
        }
    }
    assert(found_scanning && "Scan command should show scanning message");
    
    // Cleanup
    fs::remove_all(test_dir);
    
    std::cout << "✓ Scan command tests passed" << std::endl;
}

int main() {
    try {
        TestCommandParsing();
        TestShellInitialization();
        TestCaseInsensitiveCommands();
        TestMarkCommandValidation();
        TestScanCommand();
        
        std::cout << "\n✓ All interactive shell tests passed!" << std::endl;
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "Test failed: " << e.what() << std::endl;
        return 1;
    }
}
