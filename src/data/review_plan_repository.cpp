#include "data/review_plan_repository.h"
#include "serialization.h"
#include <stdexcept>

ReviewPlan ReviewPlanRepository::Load(const fs::path& file) {
    ReviewPlan plan;
    
    // Use the TSV utilities from serialization.h
    if (!tsv::read_review_plan(file.string(), plan)) {
        // If file doesn't exist or is empty, return empty plan
        // This is not an error condition
        return plan;
    }
    
    return plan;
}

void ReviewPlanRepository::Save(const fs::path& file, const ReviewPlan& plan) {
    // Use the TSV utilities from serialization.h
    if (!tsv::write_review_plan(file.string(), plan)) {
        throw std::runtime_error("Failed to save review plan: " + file.string());
    }
}
