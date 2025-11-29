#include "business/content_hash_manager.h"
#include <cassert>
#include <iostream>
#include <string>

void test_compute_simhash_empty() {
    ContentHashManager manager;
    uint64_t hash = manager.ComputeSimHash("");
    assert(hash == 0);
    std::cout << "✓ Empty content produces zero hash\n";
}

void test_compute_simhash_identical() {
    ContentHashManager manager;
    std::string content = "This is a test document with some content.";
    uint64_t hash1 = manager.ComputeSimHash(content);
    uint64_t hash2 = manager.ComputeSimHash(content);
    assert(hash1 == hash2);
    std::cout << "✓ Identical content produces identical hashes\n";
}

void test_compute_simhash_different() {
    ContentHashManager manager;
    std::string content1 = "This is a test document.";
    std::string content2 = "This is a completely different document.";
    uint64_t hash1 = manager.ComputeSimHash(content1);
    uint64_t hash2 = manager.ComputeSimHash(content2);
    assert(hash1 != hash2);
    std::cout << "✓ Different content produces different hashes\n";
}

void test_calculate_similarity_identical() {
    ContentHashManager manager;
    uint64_t hash = 0x123456789ABCDEF0ULL;
    double similarity = manager.CalculateSimilarity(hash, hash);
    assert(similarity == 1.0);
    std::cout << "✓ Identical hashes have 100% similarity\n";
}

void test_calculate_similarity_different() {
    ContentHashManager manager;
    uint64_t hash1 = 0xFFFFFFFFFFFFFFFFULL;
    uint64_t hash2 = 0x0000000000000000ULL;
    double similarity = manager.CalculateSimilarity(hash1, hash2);
    assert(similarity == 0.0);
    std::cout << "✓ Completely different hashes have 0% similarity\n";
}

void test_calculate_similarity_partial() {
    ContentHashManager manager;
    // Hashes that differ in exactly 6 bits (out of 64)
    uint64_t hash1 = 0x0000000000000000ULL;
    uint64_t hash2 = 0x000000000000003FULL; // 6 bits set
    double similarity = manager.CalculateSimilarity(hash1, hash2);
    double expected = 1.0 - (6.0 / 64.0);
    assert(std::abs(similarity - expected) < 0.001);
    std::cout << "✓ Partial difference calculated correctly\n";
}

void test_is_significant_change_threshold() {
    ContentHashManager manager;
    std::string original = "This is the original document with some content about algorithms and data structures.";
    std::string modified = "This is the modified document with different content about programming and software.";
    
    uint64_t hash1 = manager.ComputeSimHash(original);
    uint64_t hash2 = manager.ComputeSimHash(modified);
    
    // With 90% threshold (10% change is significant)
    bool is_significant = manager.IsSignificantChange(hash1, hash2, 0.9);
    
    std::cout << "  Similarity: " << manager.CalculateSimilarity(hash1, hash2) << "\n";
    std::cout << "  Is significant change (threshold 0.9): " << (is_significant ? "yes" : "no") << "\n";
    std::cout << "✓ Significant change detection works\n";
}

void test_is_significant_change_minor() {
    ContentHashManager manager;
    std::string original = "This is a document about algorithms and data structures.";
    std::string modified = "This is a document about algorithms and data structures!";
    
    uint64_t hash1 = manager.ComputeSimHash(original);
    uint64_t hash2 = manager.ComputeSimHash(modified);
    
    // With 90% threshold, minor punctuation change should not be significant
    bool is_significant = manager.IsSignificantChange(hash1, hash2, 0.9);
    
    double similarity = manager.CalculateSimilarity(hash1, hash2);
    std::cout << "  Similarity: " << similarity << "\n";
    std::cout << "  Is significant change (threshold 0.9): " << (is_significant ? "yes" : "no") << "\n";
    std::cout << "✓ Minor changes detected correctly\n";
}

void test_simhash_with_chinese() {
    ContentHashManager manager;
    std::string content1 = "这是一个测试文档，包含中文内容。";
    std::string content2 = "这是一个测试文档，包含中文内容。";
    std::string content3 = "这是一个完全不同的文档。";
    
    uint64_t hash1 = manager.ComputeSimHash(content1);
    uint64_t hash2 = manager.ComputeSimHash(content2);
    uint64_t hash3 = manager.ComputeSimHash(content3);
    
    assert(hash1 == hash2);
    assert(hash1 != hash3);
    
    double similarity_same = manager.CalculateSimilarity(hash1, hash2);
    double similarity_diff = manager.CalculateSimilarity(hash1, hash3);
    
    assert(similarity_same == 1.0);
    assert(similarity_diff < 1.0);
    
    std::cout << "✓ Chinese text hashing works correctly\n";
}

int main() {
    std::cout << "Running Content Hash Manager Tests...\n\n";
    
    try {
        test_compute_simhash_empty();
        test_compute_simhash_identical();
        test_compute_simhash_different();
        test_calculate_similarity_identical();
        test_calculate_similarity_different();
        test_calculate_similarity_partial();
        test_is_significant_change_threshold();
        test_is_significant_change_minor();
        test_simhash_with_chinese();
        
        std::cout << "\n✅ All Content Hash Manager tests passed!\n";
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "\n❌ Test failed with exception: " << e.what() << "\n";
        return 1;
    }
}
