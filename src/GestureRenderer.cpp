#include "GestureRenderer.hpp"
#include <hyprland/src/Compositor.hpp>
#include <hyprland/src/render/OpenGL.hpp>
#include <hyprland/src/render/Renderer.hpp>
#include <cmath>
#include <hyprutils/math/Vector2D.hpp>

void GestureRenderer::render(const PHLMONITOR& monitor, const std::vector<Vector2D>& path) {
    if (path.size() < 2)
        return;

    renderPath(monitor, path);
    renderStartPoint(monitor, path.front());
    renderEndPoint(monitor, path.back());
    renderTestText(monitor);
}

void GestureRenderer::renderPath(const PHLMONITOR& monitor, const std::vector<Vector2D>& path) {
    const Vector2D monitorPos = monitor->m_position;
    const double scale = monitor->m_scale;
    CRegion damage{0, 0, INT16_MAX, INT16_MAX};

    // Draw the gesture path as line segments
    for (size_t i = 0; i < path.size() - 1; i++) {
        const auto& p1 = path[i];
        const auto& p2 = path[i + 1];

        // Convert to monitor-local coordinates
        double x1 = (p1.x - monitorPos.x) * scale;
        double y1 = (p1.y - monitorPos.y) * scale;
        double x2 = (p2.x - monitorPos.x) * scale;
        double y2 = (p2.y - monitorPos.y) * scale;

        // Create a box representing the line segment (thicker for visibility)
        CBox box = {
            std::min(x1, x2) - 3,
            std::min(y1, y2) - 3,
            std::abs(x2 - x1) + 6,
            std::abs(y2 - y1) + 6
        };
        box.round();

        // Draw line with a nice blue color
        g_pHyprOpenGL->renderRect(box, CHyprColor{0.2f, 0.6f, 1.0f, 0.8f}, {.damage = &damage});
    }
}

void GestureRenderer::renderStartPoint(const PHLMONITOR& monitor, const Vector2D& point) {
    const Vector2D monitorPos = monitor->m_position;
    const double scale = monitor->m_scale;
    CRegion damage{0, 0, INT16_MAX, INT16_MAX};

    CBox startBox = {
        (point.x - monitorPos.x) * scale - 8,
        (point.y - monitorPos.y) * scale - 8,
        16, 16
    };
    startBox.round();
    g_pHyprOpenGL->renderRect(startBox, CHyprColor{0.2f, 1.0f, 0.2f, 0.9f}, {.damage = &damage, .round = 8});
}

void GestureRenderer::renderEndPoint(const PHLMONITOR& monitor, const Vector2D& point) {
    const Vector2D monitorPos = monitor->m_position;
    const double scale = monitor->m_scale;
    CRegion damage{0, 0, INT16_MAX, INT16_MAX};

    CBox endBox = {
        (point.x - monitorPos.x) * scale - 8,
        (point.y - monitorPos.y) * scale - 8,
        16, 16
    };
    endBox.round();
    g_pHyprOpenGL->renderRect(endBox, CHyprColor{1.0f, 0.2f, 0.2f, 0.9f}, {.damage = &damage, .round = 8});
}

void GestureRenderer::renderTestText(const PHLMONITOR& monitor) {
    CRegion damage{0, 0, INT16_MAX, INT16_MAX};

    SP<CTexture> textTexture = g_pHyprOpenGL->renderText("THIS IS A TEST", CHyprColor{0.2f, 0.6f, 1.0f, 0.8f}, 12);
    CBox pos = {
        (monitor->m_transformedSize.x - textTexture->m_size.x) / 2,  // center horizontally
        (monitor->m_transformedSize.y - textTexture->m_size.y) / 2,  // center vertically
        textTexture->m_size.x,
        textTexture->m_size.y
    };
    g_pHyprOpenGL->renderTexture(textTexture, pos, {.damage = &damage});
}
