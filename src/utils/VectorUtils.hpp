#pragma once
#include <hyprutils/math/Vector2D.hpp>
#include <cmath>

 using namespace Hyprutils::Math;
namespace VectorUtils {

    /**
     * Returns the direction difference of 2 vectors
     * Range: (-1, 0, 1]
     * 0 = same direction
     * 1 = opposite direction
     * + and - indicate if the direction difference is counter clockwise (+) or clockwise (-)
     **/
    double vectorDirectionDifference(const Vector2D& v1, const Vector2D& v2) {
        // calculate the difference of the vectors angle
        double angleDifference = std::atan2(v1.x, v1.y) - std::atan2(v2.x, v2.y);

        // normalize interval to [PI, -PI)
        if (angleDifference > M_PI)
            angleDifference -= 2 * M_PI;
        else if (angleDifference <= -M_PI)
            angleDifference += 2 * M_PI;

        // shift range from [PI, -PI) to [1, -1)
        return angleDifference / M_PI;
    }
}
