#pragma once

#include <vector>
#include <hyprland/src/helpers/Monitor.hpp>
#include "GestureManager.hpp"

class GestureRenderer {
public:
    GestureRenderer() = default;
    ~GestureRenderer() = default;

    void render(const PHLMONITOR& monitor, const std::vector<Vector2D>& path);

private:
    void renderPath(const PHLMONITOR& monitor, const std::vector<Vector2D>& path);
    void renderStartPoint(const PHLMONITOR& monitor, const Vector2D& point);
    void renderEndPoint(const PHLMONITOR& monitor, const Vector2D& point);
    void renderTestText(const PHLMONITOR& monitor);
};
