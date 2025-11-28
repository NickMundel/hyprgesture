#pragma once
#include <vector>
#include <optional>
#include <hyprutils/math/Vector2D.hpp>

using namespace Hyprutils::Math;

class PatternConstructor {
    public:
        PatternConstructor(double differenceThreshold, double distanceThreshold);
        ~PatternConstructor() = default;
        double differenceThreshold;
        double distanceThreshold;
        enum PASSED {
            NO_THRESHOLD,
            DISTANCE_THRESHOLD,
            DIFFERENCE_THRESHOLD,
        };
        PASSED addPoint(Vector2D in);
        std::vector<Vector2D> getPattern;

    private:
        std::optional<Vector2D> m_lastExtractedPoint;
        std::optional<Vector2D> m_previousPoint;
        std::optional<Vector2D> m_lastPoint;
        std::optional<Vector2D> m_previousVector;
        std::vector<Vector2D> m_extractedVectors;

};
