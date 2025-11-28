#pragma once
#include "IPatternMatcher.hpp"

class SimilarityMatcher : public IPatternMatcher {
public:
    ~SimilarityMatcher();

    double match() override;
};
