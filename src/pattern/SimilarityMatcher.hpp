#pragma once
#include "IPatternMatcher.hpp"

class SimilarityMatcher : public IPatternMatcher {
public:
    ~SimilarityMatcher();

    double match(std::vector<Vector2D> patternA, std::vector<Vector2D> patternB) override;
};
