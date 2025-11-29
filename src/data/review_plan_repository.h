#pragma once

#include "models.h"
#include <filesystem>

namespace fs = std::filesystem;

// Interface for review plan repository
class IReviewPlanRepository {
public:
    virtual ~IReviewPlanRepository() = default;
    virtual ReviewPlan Load(const fs::path& file) = 0;
    virtual void Save(const fs::path& file, const ReviewPlan& plan) = 0;
};

// TSV-based review plan repository
class ReviewPlanRepository : public IReviewPlanRepository {
public:
    ReviewPlan Load(const fs::path& file) override;
    void Save(const fs::path& file, const ReviewPlan& plan) override;
};
