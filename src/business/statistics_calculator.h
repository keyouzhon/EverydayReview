#pragma once

#include "models.h"

// Interface for statistics calculator
class IStatisticsCalculator {
public:
    virtual ~IStatisticsCalculator() = default;
    virtual int CalculateStreak(const SessionState& state) = 0;
    virtual int CalculateTotalReviews(const ReviewPlan& plan) = 0;
    virtual double CalculateRetentionRate(const ReviewPlan& plan) = 0;
    virtual std::vector<int> GetReviewPressure(const ReviewPlan& plan, int days) = 0;
};

// Statistics calculator implementation
class StatisticsCalculator : public IStatisticsCalculator {
public:
    int CalculateStreak(const SessionState& state) override;
    int CalculateTotalReviews(const ReviewPlan& plan) override;
    double CalculateRetentionRate(const ReviewPlan& plan) override;
    std::vector<int> GetReviewPressure(const ReviewPlan& plan, int days) override;
};
