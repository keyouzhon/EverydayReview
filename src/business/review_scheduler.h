#pragma once

#include "models.h"
#include <vector>

// Interface for review scheduler
class IReviewScheduler {
public:
    virtual ~IReviewScheduler() = default;
    virtual void ApplyReview(ReviewEntry& entry, ReviewRating rating, std::time_t now) = 0;
    virtual std::vector<DueItem> GetDueItems(const ReviewPlan& plan, std::time_t now) = 0;
};

// FSRS-based review scheduler
class ReviewScheduler : public IReviewScheduler {
public:
    explicit ReviewScheduler(const FsrsParams& params);
    
    void ApplyReview(ReviewEntry& entry, ReviewRating rating, std::time_t now) override;
    std::vector<DueItem> GetDueItems(const ReviewPlan& plan, std::time_t now) override;

private:
    FsrsParams params_;
};
