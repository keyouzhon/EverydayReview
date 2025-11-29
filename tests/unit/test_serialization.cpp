#include "../../include/models.h"
#include "../../include/serialization.h"
#include <cassert>
#include <iostream>
#include <filesystem>
#include <ctime>

namespace fs = std::filesystem;

void test_review_entry_json_roundtrip() {
    std::cout << "Testing ReviewEntry JSON serialization roundtrip..." << std::endl;
    
    ReviewEntry original;
    original.created = 1700000000;
    original.last_review = 1700100000;
    original.due = 1700200000;
    original.difficulty = 5.5;
    original.stability = 3.2;
    original.reps = 5;
    original.lapses = 2;
    
    // Serialize to JSON
    nlohmann::json j = original;
    
    // Deserialize from JSON
    ReviewEntry deserialized = j.get<ReviewEntry>();
    
    // Verify
    assert(deserialized.created == original.created);
    assert(deserialized.last_review == original.last_review);
    assert(deserialized.due == original.due);
    assert(deserialized.difficulty == original.difficulty);
    assert(deserialized.stability == original.stability);
    assert(deserialized.reps == original.reps);
    assert(deserialized.lapses == original.lapses);
    
    std::cout << "  [PASS] ReviewEntry JSON roundtrip passed" << std::endl;
}

void test_session_state_json_roundtrip() {
    std::cout << "Testing SessionState JSON serialization roundtrip..." << std::endl;
    
    SessionState original;
    original.date = "2024-01-15";
    original.reviewed_today = {"note1.md", "note2.md", "note3.md"};
    original.ratings["note1.md"] = ReviewRating::Good;
    original.ratings["note2.md"] = ReviewRating::Easy;
    original.ratings["note3.md"] = ReviewRating::Hard;
    original.total_reviews_today = 3;
    original.session_start = 1700000000;
    original.last_update = 1700100000;
    
    // Serialize to JSON
    nlohmann::json j = original;
    
    // Deserialize from JSON
    SessionState deserialized = j.get<SessionState>();
    
    // Verify
    assert(deserialized.date == original.date);
    assert(deserialized.reviewed_today == original.reviewed_today);
    assert(deserialized.ratings == original.ratings);
    assert(deserialized.total_reviews_today == original.total_reviews_today);
    assert(deserialized.session_start == original.session_start);
    assert(deserialized.last_update == original.last_update);
    
    std::cout << "  [PASS] SessionState JSON roundtrip passed" << std::endl;
}

void test_content_hash_map_json_roundtrip() {
    std::cout << "Testing ContentHashMap JSON serialization roundtrip..." << std::endl;
    
    ContentHashMap original;
    original.file_hashes["file1.md"] = 0x123456789ABCDEF0ULL;
    original.file_hashes["file2.md"] = 0xFEDCBA9876543210ULL;
    original.file_hashes["file3.md"] = 0x1111111111111111ULL;
    original.last_updated = 1700000000;
    
    // Serialize to JSON
    nlohmann::json j = original;
    
    // Deserialize from JSON
    ContentHashMap deserialized = j.get<ContentHashMap>();
    
    // Verify
    assert(deserialized.file_hashes == original.file_hashes);
    assert(deserialized.last_updated == original.last_updated);
    
    std::cout << "  [PASS] ContentHashMap JSON roundtrip passed" << std::endl;
}

void test_review_plan_json_roundtrip() {
    std::cout << "Testing ReviewPlan JSON serialization roundtrip..." << std::endl;
    
    ReviewPlan original;
    
    ReviewEntry entry1;
    entry1.created = 1700000000;
    entry1.last_review = 1700100000;
    entry1.due = 1700200000;
    entry1.difficulty = 5.5;
    entry1.stability = 3.2;
    entry1.reps = 5;
    entry1.lapses = 2;
    
    ReviewEntry entry2;
    entry2.created = 1700000001;
    entry2.last_review = 1700100001;
    entry2.due = 1700200001;
    entry2.difficulty = 6.0;
    entry2.stability = 4.0;
    entry2.reps = 3;
    entry2.lapses = 1;
    
    original.entries["note1.md"] = entry1;
    original.entries["note2.md"] = entry2;
    
    // Serialize to JSON
    nlohmann::json j = original;
    
    // Deserialize from JSON
    ReviewPlan deserialized = j.get<ReviewPlan>();
    
    // Verify
    assert(deserialized.entries.size() == original.entries.size());
    assert(deserialized.entries["note1.md"].difficulty == original.entries["note1.md"].difficulty);
    assert(deserialized.entries["note2.md"].stability == original.entries["note2.md"].stability);
    
    std::cout << "  [PASS] ReviewPlan JSON roundtrip passed" << std::endl;
}

void test_tsv_write_and_read() {
    std::cout << "Testing TSV write and read..." << std::endl;
    
    const std::string test_file = "test_review_plan.tsv";
    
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
    
    // Write to TSV
    bool write_success = tsv::write_review_plan(test_file, original);
    assert(write_success);
    
    // Read from TSV
    ReviewPlan loaded;
    bool read_success = tsv::read_review_plan(test_file, loaded);
    assert(read_success);
    
    // Verify
    assert(loaded.entries.size() == original.entries.size());
    assert(loaded.entries.count("algorithms/sorting.md") > 0);
    assert(loaded.entries.count("cpp/templates.md") > 0);
    
    const auto& loaded_entry1 = loaded.entries["algorithms/sorting.md"];
    assert(loaded_entry1.created == entry1.created);
    assert(loaded_entry1.last_review == entry1.last_review);
    assert(loaded_entry1.due == entry1.due);
    assert(std::abs(loaded_entry1.difficulty - entry1.difficulty) < 0.01);
    assert(std::abs(loaded_entry1.stability - entry1.stability) < 0.01);
    assert(loaded_entry1.reps == entry1.reps);
    assert(loaded_entry1.lapses == entry1.lapses);
    
    // Clean up
    fs::remove(test_file);
    
    std::cout << "  [PASS] TSV write and read passed" << std::endl;
}

void test_json_file_io() {
    std::cout << "Testing JSON file I/O..." << std::endl;
    
    const std::string test_file = "test_session.json";
    
    // Create test data
    SessionState original;
    original.date = "2024-01-15";
    original.reviewed_today = {"note1.md", "note2.md"};
    original.ratings["note1.md"] = ReviewRating::Good;
    original.ratings["note2.md"] = ReviewRating::Easy;
    original.total_reviews_today = 2;
    original.session_start = 1700000000;
    original.last_update = 1700100000;
    
    // Write to file
    bool write_success = json_io::write_json(test_file, original);
    assert(write_success);
    
    // Read from file
    SessionState loaded;
    bool read_success = json_io::read_json(test_file, loaded);
    assert(read_success);
    
    // Verify
    assert(loaded.date == original.date);
    assert(loaded.reviewed_today == original.reviewed_today);
    assert(loaded.ratings == original.ratings);
    assert(loaded.total_reviews_today == original.total_reviews_today);
    assert(loaded.session_start == original.session_start);
    assert(loaded.last_update == original.last_update);
    
    // Clean up
    fs::remove(test_file);
    
    std::cout << "  [PASS] JSON file I/O passed" << std::endl;
}

void test_malformed_tsv_handling() {
    std::cout << "Testing malformed TSV handling..." << std::endl;
    
    const std::string test_file = "test_malformed.tsv";
    
    // Create a TSV file with some malformed lines
    std::ofstream file(test_file);
    file << "path\tcreated\tlast_review\tdue\tdifficulty\tstability\treps\tlapses\n";
    file << "good.md\t1700000000\t1700100000\t1700200000\t5.50\t3.20\t5\t2\n";
    file << "bad_line_missing_fields\t1700000000\t1700100000\n";  // Malformed
    file << "another_good.md\t1700000001\t1700100001\t1700200001\t6.00\t4.00\t3\t1\n";
    file << "\n";  // Empty line
    file << "bad_line_invalid_number\t1700000000\tinvalid\t1700200000\t5.50\t3.20\t5\t2\n";  // Malformed
    file.close();
    
    // Read the file
    ReviewPlan plan;
    bool read_success = tsv::read_review_plan(test_file, plan);
    assert(read_success);
    
    // Should have loaded only the good entries
    assert(plan.entries.size() == 2);
    assert(plan.entries.count("good.md") > 0);
    assert(plan.entries.count("another_good.md") > 0);
    
    // Clean up
    fs::remove(test_file);
    
    std::cout << "  [PASS] Malformed TSV handling passed" << std::endl;
}

void test_malformed_json_handling() {
    std::cout << "Testing malformed JSON handling..." << std::endl;
    
    const std::string test_file = "test_malformed.json";
    
    // Create a malformed JSON file
    std::ofstream file(test_file);
    file << "{ invalid json content }";
    file.close();
    
    // Try to read it
    SessionState state;
    bool read_success = json_io::read_json(test_file, state);
    assert(!read_success);  // Should fail gracefully
    
    // Clean up
    fs::remove(test_file);
    
    std::cout << "  [PASS] Malformed JSON handling passed" << std::endl;
}

int main() {
    std::cout << "\n=== Running Serialization Tests ===\n" << std::endl;
    
    try {
        test_review_entry_json_roundtrip();
        test_session_state_json_roundtrip();
        test_content_hash_map_json_roundtrip();
        test_review_plan_json_roundtrip();
        test_tsv_write_and_read();
        test_json_file_io();
        test_malformed_tsv_handling();
        test_malformed_json_handling();
        
        std::cout << "\n=== All Serialization Tests Passed! ===\n" << std::endl;
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "\n[FAIL] Test failed with exception: " << e.what() << std::endl;
        return 1;
    }
}
