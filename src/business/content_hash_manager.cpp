#include "business/content_hash_manager.h"
#include <functional>
#include <sstream>
#include <cctype>
#include <algorithm>

namespace {
    // Tokenize content into words
    std::vector<std::string> Tokenize(const std::string& content) {
        std::vector<std::string> tokens;
        std::string token;
        
        for (char c : content) {
            // Consider alphanumeric characters and some punctuation as part of tokens
            if (std::isalnum(static_cast<unsigned char>(c)) || 
                (c & 0x80)) {  // UTF-8 multi-byte character
                token += c;
            } else if (!token.empty()) {
                tokens.push_back(token);
                token.clear();
            }
        }
        
        if (!token.empty()) {
            tokens.push_back(token);
        }
        
        return tokens;
    }
    
    // Count number of set bits (population count)
    int PopCount(uint64_t x) {
        int count = 0;
        while (x) {
            count += x & 1;
            x >>= 1;
        }
        return count;
    }
}

uint64_t ContentHashManager::ComputeSimHash(const std::string& content) {
    // 1. Tokenize content
    std::vector<std::string> tokens = Tokenize(content);
    
    // Handle empty content
    if (tokens.empty()) {
        return 0;
    }
    
    // 2. Initialize feature vector (64 dimensions)
    std::vector<int> v(64, 0);
    
    // 3. Process each token
    for (const auto& token : tokens) {
        // Compute hash for this token
        uint64_t hash = std::hash<std::string>{}(token);
        
        // Update feature vector based on hash bits
        for (int i = 0; i < 64; ++i) {
            if (hash & (1ULL << i)) {
                v[i]++;
            } else {
                v[i]--;
            }
        }
    }
    
    // 4. Generate final SimHash
    uint64_t simhash = 0;
    for (int i = 0; i < 64; ++i) {
        if (v[i] > 0) {
            simhash |= (1ULL << i);
        }
    }
    
    return simhash;
}

double ContentHashManager::CalculateSimilarity(uint64_t hash1, uint64_t hash2) {
    // Calculate Hamming distance using XOR
    uint64_t xor_result = hash1 ^ hash2;
    int hamming_distance = PopCount(xor_result);
    
    // Convert to similarity percentage (1.0 = identical, 0.0 = completely different)
    return 1.0 - (hamming_distance / 64.0);
}

bool ContentHashManager::IsSignificantChange(uint64_t oldHash, uint64_t newHash, double threshold) {
    // Calculate similarity
    double similarity = CalculateSimilarity(oldHash, newHash);
    
    // If similarity is below threshold, it's a significant change
    // threshold of 0.9 means 10% change is significant
    return similarity < threshold;
}
