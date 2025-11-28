#include "GestureOverlay.hpp"
#include "GestureManager.hpp"
#include "GestureRenderer.hpp"
#include <hyprland/src/Compositor.hpp>
#include <hyprland/src/render/Renderer.hpp>
#include <hyprland/src/render/OpenGL.hpp>

CGestureOverlay::CGestureOverlay(GestureManager* manager) : m_manager(manager) {
    // Constructor
}

void CGestureOverlay::draw(const CRegion& damage) {
    if (!m_manager)
        return;

    const auto PMONITOR = m_manager->getMonitor().lock();
    if (!PMONITOR)
        return;

    GestureRenderer renderer;
    renderer.render(PMONITOR, m_manager->getPath());
}

bool CGestureOverlay::needsLiveBlur() {
    return false;
}

bool CGestureOverlay::needsPrecomputeBlur() {
    return false;
}

std::optional<CBox> CGestureOverlay::boundingBox() {
    const auto PMONITOR = g_pCompositor->m_lastMonitor.lock();
    if (!PMONITOR)
        return std::nullopt;

    return CBox{{}, PMONITOR->m_size};
}

CRegion CGestureOverlay::opaqueRegion() {
    // Return empty region since we're drawing transparent overlays
    return CRegion{};
}
