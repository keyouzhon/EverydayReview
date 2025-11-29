#include "data/review_plan_repository.h"
#include "data/session_state_repository.h"
#include "data/hash_map_repository.h"
#include "data/file_discovery.h"
#include <cassert>
#include <iostream>
#include <filesystem>
#include <fstream>

namespace fs = std::filesystem;

void test_review_plan_repository() {
    std::cout << "Testing ReviewPlanRepository..." << std::endl;
    
    const std::string test_file = "test_review_plan_repo.tsv";
    
    // Create test data
    ReviewPlan original;
    
    ReviewEntry entry1;
    entry1.created = 1700000000;
    entry1.last_review = 1700100000;
    entry1.due = 1700200000;
    entry1.difficulty = 5.50;
    entry1.stability = 3.20;
    entry1.reps = 5;
    entry1.lapses = 2;
    
    ReviewEntry entry2;
    entry2.created = 1700000001;
    entry2.last_review = 1700100001;
    entry2.due = 1700200001;
    entry2.difficulty = 6.00;
    entry2.stability = 4.00;
    entry2.reps = 3;
    entry2.lapses = 1;
    
    original.entries["algorithms/sorting.md"] = entry1;
    original.entries["cpp/templates.md"] = entry2;
    
    // Test Save
    ReviewPlanRepository repo;
    repo.Save(test_file, original);
    assert(fs::exists(test_file));
    
    // Test Load
    ReviewPlan loaded = repo.Load(test_file);
    assert(loaded.entries.size() == 2);
    assert(loaded.entries.count("algorithms/sorting.md") > 0);
    assert(loaded.entries.count("cpp/templates.md") > 0);
    
    const auto& loaded_entry1 = loaded.entries["algorithms/sorting.md"];
    assert(loaded_entry1.created == entry1.created);
    assert(loaded_entry1.reps == entry1.reps);
    
    // Test Load non-existent file (should return empty plan)
    ReviewPlan empty = repo.Load("nonexistent.tsv");
    assert(empty.entries.empty());
    
    // Clean up
    fs::remove(test_file);
    
    std::cout << "  [PASS] ReviewPlanRepository tests passed" << std::endl;
}

void test_session_state_repository() {
    std::cout << "Testing SessionStateRepository..." << std::endl;
    
    const std::string test_file = "test_session_repo.json";
    
    // Create test data
    SessionState original;
    original.date = "2024-01-15";
    original.reviewed_today = {"note1.md", "note2.md"};
    original.ratings["note1.md"] = ReviewRating::Good;
    original.ratings["note2.md"] = ReviewRating::Easy;
    original.total_reviews_today = 2;
    original.session_start = 1700000000;
    original.last_update = 1700100000;
    
    // Test Save
    SessionStateRepository repo;
    repo.Save(test_file, original);
    assert(fs::exists(test_file));
    
    // Test Load
    SessionState loaded = repo.Load(test_file);
    assert(loaded.date == original.date);
    assert(loaded.reviewed_today.size() == 2);
    assert(loaded.total_reviews_today == 2);
    
    // Test Load non-existent file (should return empty state)
    SessionState empty = repo.Load("nonexistent.json");
    assert(empty.date.empty());
    
    // Clean up
    fs::remove(test_file);
    
    std::cout << "  [PASS] SessionStateRepository tests passed" << std::endl;
}

void test_hash_map_repository() {
    std::cout << "Testing HashMapRepository..." << std::endl;
    
    const std::string test_file = "test_hashmap_repo.json";
    
    // Create test data
    ContentHashMap original;
    original.file_hashes["file1.md"] = 0x123456789ABCDEF0ULL;
    original.file_hashes["file2.md"] = 0xFEDCBA9876543210ULL;
    original.last_updated = 1700000000;
    
    // Test Save
    HashMapRepository repo;
    repo.Save(test_file, original);
    assert(fs::exists(test_file));
    
    // Test Load
    ContentHashMap loaded = repo.Load(test_file);
    assert(loaded.file_hashes.size() == 2);
    assert(loaded.file_hashes["file1.md"] == 0x123456789ABCDEF0ULL);
    assert(loaded.last_updated == 1700000000);
    
    // Test Load non-existent file (should return empty map)
    ContentHashMap empty = repo.Load("nonexistent.json");
    assert(empty.file_hashes.empty());
    
    // Clean up
    fs::remove(test_file);
    
    std::cout << "  [PASS] HashMapRepository tests passed" << std::endl;
}

void test_file_discovery() {
    std::cout << "Testing FileDiscovery..." << std::endl;
    
    // Create a temporary directory structure
    const std::string test_dir = "test_discovery";
    fs::create_directory(test_dir);
    fs::create_directory(test_dir + "/subdir1");
    fs::create_directory(test_dir + "/subdir2");
    fs::create_directory(test_dir + "/.hidden");  // Should be skipped
    
    // Create some test files
    std::ofstream(test_dir + "/file1.md") << "# File 1";
    std::ofstream(test_dir + "/file2.txt") << "Not markdown";  // Should be skipped
    std::ofstream(test_dir + "/subdir1/file3.md") << "# File 3";
    std::ofstream(test_dir + "/subdir2/file4.md") << "# File 4";
    std::ofstream(test_dir + "/.hidden/file5.md") << "# Hidden";  // Should be skipped
    
    // Test discovery
    auto files = FileDiscovery::DiscoverMarkdownFiles(test_dir);
    
    // Should find exactly 3 .md files (file1.md, file3.md, file4.md)
    // Hidden directory files should be excluded
    assert(files.size() == 3);
    
    // Verify that non-.md files are excluded
    bool has_txt = false;
    for (const auto& f : files) {
        if (f.extension() == ".txt") {
            has_txt = true;
        }
    }
    assert(!has_txt && "Should not include .txt files");
    
    // Verify files are sorted
    for (size_t i = 1; i < files.size(); ++i) {
        assert(files[i-1] < files[i]);
    }
    
    // Test with non-existent directory
    auto empty = FileDiscovery::DiscoverMarkdownFiles("nonexistent_dir");
    assert(empty.empty());
    
    // Clean up
    fs::remove_all(test_dir);
    
    std::cout << "  [PASS] FileDiscovery tests passed" << std::endl;
}

int main() {
    std::cout << "\n=== Running Data Access Layer Tests ===\n" << std::endl;
    
    try {
        test_review_plan_repository();
        test_session_state_repository();
        test_hash_map_repository();
        test_file_discovery();
        
        std::cout << "\n=== All Data Access Layer Tests Passed! ===\n" << std::endl;
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "\n[FAIL] Test failed with exception: " << e.what() << std::endl;
        return 1;
    }
}
