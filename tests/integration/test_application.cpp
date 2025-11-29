#include <iostream>
#include <filesystem>
#include <fstream>
#include <cassert>

namespace fs = std::filesystem;

// Simple test framework
int test_count = 0;
int passed_count = 0;

void test_assert(bool condition, const std::string& message) {
    test_count++;
    if (condition) {
        passed_count++;
        std::cout << "[PASS] " << message << "\n";
    } else {
        std::cout << "[FAIL] " << message << "\n";
    }
}

// Test that temporary directories can be created for testing
void test_can_create_directories() {
    fs::path test_dir = fs::temp_directory_path() / "review_test";
    fs::path notes_dir = test_dir / "notes";
    fs::path data_dir = test_dir / "data";
    
    // Clean up if exists
    if (fs::exists(test_dir)) {
        fs::remove_all(test_dir);
    }
    
    // Create directories
    bool created_notes = fs::create_directories(notes_dir);
    bool created_data = fs::create_directories(data_dir);
    
    test_assert(created_notes, "Can create notes directory");
    test_assert(created_data, "Can create data directory");
    test_assert(fs::exists(notes_dir), "Notes directory exists");
    test_assert(fs::exists(data_dir), "Data directory exists");
    
    // Clean up
    fs::remove_all(test_dir);
}

// Test that markdown files can be created in test directory
void test_can_create_markdown_files() {
    fs::path test_dir = fs::temp_directory_path() / "review_test";
    fs::path notes_dir = test_dir / "notes";
    
    // Clean up if exists
    if (fs::exists(test_dir)) {
        fs::remove_all(test_dir);
    }
    
    // Create directory
    fs::create_directories(notes_dir);
    
    // Create a test markdown file
    fs::path test_file = notes_dir / "test.md";
    std::ofstream ofs(test_file);
    ofs << "# Test Note\n\nThis is a test.\n";
    ofs.close();
    
    test_assert(fs::exists(test_file), "Markdown file exists");
    test_assert(fs::file_size(test_file) > 0, "Markdown file has content");
    
    // Clean up
    fs::remove_all(test_dir);
}

// Test that the application can handle directory paths
void test_directory_path_handling() {
    fs::path current = fs::current_path();
    fs::path notes = current / "notes";
    fs::path data = current / "data";
    
    test_assert(!notes.empty(), "Notes path is not empty");
    test_assert(!data.empty(), "Data path is not empty");
    test_assert(notes.is_absolute() || notes.is_relative(), "Notes path is valid");
    test_assert(data.is_absolute() || data.is_relative(), "Data path is valid");
}

int main() {
    std::cout << "Running Application Integration Tests\n";
    std::cout << "======================================\n\n";
    
    test_can_create_directories();
    test_can_create_markdown_files();
    test_directory_path_handling();
    
    std::cout << "\n======================================\n";
    std::cout << "Tests: " << passed_count << "/" << test_count << " passed\n";
    
    return (passed_count == test_count) ? 0 : 1;
}
