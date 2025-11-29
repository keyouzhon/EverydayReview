#pragma once

#include "models.h"
#include <string>

// Interface for content hash manager
class IContentHashManager {
public:
    virtual ~IContentHashManager() = default;
    virtual uint64_t ComputeSimHash(const std::string& content) = 0;
    virtual double CalculateSimilarity(uint64_t hash1, uint64_t hash2) = 0;
    virtual bool IsSignificantChange(uint64_t oldHash, uint64_t newHash, double threshold) = 0;
};

// SimHash-based content hash manager
class ContentHashManager : public IContentHashManager {
public:
    uint64_t ComputeSimHash(const std::string& content) override;
    double CalculateSimilarity(uint64_t hash1, uint64_t hash2) override;
    bool IsSignificantChange(uint64_t oldHash, uint64_t newHash, double threshold) override;
};
