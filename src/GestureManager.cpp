#include "GestureManager.hpp"
#include <hyprland/src/Compositor.hpp>
#include <hyprland/src/managers/SeatManager.hpp>
#include <hyprland/src/render/Renderer.hpp>
#include <hyprland/src/devices/IKeyboard.hpp>
#include <cmath>
#include <hyprutils/math/Vector2D.hpp>

extern HANDLE PHANDLE;

GestureManager::GestureManager() {
    // Initialize state
}

void GestureManager::updateSuperKeyState() {
    if (auto KEYBOARD = g_pSeatManager->m_keyboard.lock()) {
        uint32_t mods = KEYBOARD->getModifiers();
        m_state.superPressed = (mods & HL_MODIFIER_META);
    }
}

void GestureManager::onKeyboardKey() {
    updateSuperKeyState();
}

void GestureManager::onMouseButton(SCallbackInfo& info, const IPointer::SButtonEvent& event) {
    // Right button is BTN_RIGHT (0x111 = 273)
    if (event.button != 273)
        return;

    if (event.state == WL_POINTER_BUTTON_STATE_PRESSED) {
        // Update Super key state on press
        updateSuperKeyState();

        m_state.rightButtonPressed = true;
        m_state.isDragging = false;
        m_state.pressEventSent = false;
        m_state.dragStartX = m_state.currentX;
        m_state.dragStartY = m_state.currentY;

        // Only block the initial press if Super is held (potential gesture)
        if (m_state.superPressed) {
            info.cancelled = true;
        }
    } else {
        // Release event
        if (m_state.isDragging) {
            // It was a drag - block the release event
            info.cancelled = true;
            endGesture();
        } else {
            // Not a drag - forward the press if we blocked it
            if (!m_state.pressEventSent && m_state.superPressed) {
                forwardPressEvent();
            }
            // Allow the release through normally (don't cancel)
        }

        m_state.rightButtonPressed = false;
        m_state.isDragging = false;
        m_state.pressEventSent = false;
    }
}

void GestureManager::onMouseMove(SCallbackInfo& info, const Vector2D& pos) {
    m_state.currentX = pos.x;
    m_state.currentY = pos.y;

    if (!m_state.rightButtonPressed)
        return;

    if (!m_state.isDragging && shouldStartGesture()) {
        startGesture();

        // If we already sent a press event, send a release to cancel it
        if (m_state.pressEventSent) {
            forwardReleaseEvent();
        }
    }

    if (m_state.isDragging) {
        m_gesturePath.push_back({m_state.currentX, m_state.currentY});
        g_pHyprRenderer->damageMonitor(g_pCompositor->m_lastMonitor.lock());
        // Block the move event during dragging
        info.cancelled = true;
    }
}

bool GestureManager::shouldStartGesture() const {
    if (!m_state.superPressed)
        return false;

    double dx = m_state.currentX - m_state.dragStartX;
    double dy = m_state.currentY - m_state.dragStartY;
    double distance = sqrt(dx * dx + dy * dy);

    return distance > State::DRAG_THRESHOLD;
}

void GestureManager::startGesture() {
    m_state.isDragging = true;
    m_gesturePath.clear();
    m_gesturePath.push_back({m_state.dragStartX, m_state.dragStartY});
    m_gestureMonitor = g_pCompositor->getMonitorFromVector(Vector2D{m_state.dragStartX, m_state.dragStartY});

    HyprlandAPI::addNotification(PHANDLE, "[hyprgesture] DRAG STARTED!",
                                 CHyprColor{1.0f, 0.0f, 1.0f, 1.0f}, 2000);
}

void GestureManager::endGesture() {
    m_gesturePath.clear();
    if (m_gestureMonitor.lock())
        g_pHyprRenderer->damageMonitor(m_gestureMonitor.lock());
    m_gestureMonitor.reset();
}

void GestureManager::forwardPressEvent() {
    g_pSeatManager->sendPointerButton(0, 273, WL_POINTER_BUTTON_STATE_PRESSED);
    g_pSeatManager->sendPointerFrame();
    m_state.pressEventSent = true;
}

void GestureManager::forwardReleaseEvent() {
    g_pSeatManager->sendPointerButton(0, 273, WL_POINTER_BUTTON_STATE_RELEASED);
    g_pSeatManager->sendPointerFrame();
}

bool GestureManager::shouldRender() const {
    return m_state.isDragging && m_gesturePath.size() >= 2;
}

PHLMONITORREF GestureManager::getMonitor() const {
    return m_gestureMonitor;
}

const std::vector<Vector2D>& GestureManager::getPath() const {
    return m_gesturePath;
}
