#include "PatternConstructor.hpp"
#include <cstddef>
#include <hyprutils/math/Vector2D.hpp>
#include "utils/VectorUtils.hpp"

PatternConstructor::PatternConstructor(double differenceThreshold, double distanceThreshold){
    this->differenceThreshold = differenceThreshold;
    this->distanceThreshold = distanceThreshold;
}

PatternConstructor::PASSED PatternConstructor::addPoint(Vector2D in) {
    // return variable
    double changeIndicator = 0;
    // on first point / if no previous point exists
    if (!this->m_previousPoint.has_value()) {
      // set first extracted point
      this->m_lastExtractedPoint = in;
      // set previous point to first point
      this->m_previousPoint = in;
    }

    else {
        Vector2D newVec = Vector2D(in.x - this->m_previousPoint->x, in.y - this->m_previousPoint->y);

      double vectorDistance = newVec.size();
      if (vectorDistance > this->distanceThreshold) {
        // on second point / if no previous vector exists
        if (!this->m_previousVector.has_value()) {
          // store previous vector
          this->m_previousVector = newVec;
        }
        else {
          // calculate vector difference
          double vectorDifference = VectorUtils::vectorDirectionDifference(*this->m_previousVector, newVec);
          if(std::abs(vectorDifference) > this->differenceThreshold) {
            // store new extracted vector

            this->m_extractedVectors.push_back(*this->m_previousPoint - *this->m_lastExtractedPoint);
            // update previous vector
            this->m_previousVector = newVec;
            // update last extracted point
           this->m_lastExtractedPoint = *this->m_previousPoint;
            // update change variable
            changeIndicator++;
          }
        }
        // update previous point
        this->m_previousPoint = in;
        // update change variable
        changeIndicator++;
      }
    }
    // always store the last point
    this->m_lastPoint = in;

    return (PASSED) changeIndicator;
}
