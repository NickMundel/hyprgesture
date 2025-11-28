#pragma once

#include <hyprutils/math/Vector2D.hpp>
#include <vector>
enum Algorithm {
    STRICT,
    SHAPE_INDEPENDENT,
    COMBINED

};
using Hyprutils::Math::Vector2D;
class IPatternMatcher {
public:
    virtual ~IPatternMatcher() = default;
    virtual double match(std::vector<Vector2D> patternA, std::vector<Vector2D> patternB) = 0;
};
