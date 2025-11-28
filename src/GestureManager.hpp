#pragma once

#include <vector>
#include <hyprland/src/plugins/PluginAPI.hpp>
#include <hyprland/src/helpers/Monitor.hpp>
#include <hyprland/src/devices/IPointer.hpp>

struct Point {
    double x;
    double y;
};

class GestureManager {
public:
    GestureManager();
    ~GestureManager() = default;

    // Input event handlers
    void onKeyboardKey();
    void onMouseButton(SCallbackInfo& info, const IPointer::SButtonEvent& event);
    void onMouseMove(SCallbackInfo& info, const Vector2D& pos);

    // Rendering
    bool shouldRender() const;
    PHLMONITORREF getMonitor() const;
    const std::vector<Point>& getPath() const;

private:
    struct State {
        bool rightButtonPressed = false;
        bool isDragging = false;
        bool pressEventSent = false;
        bool superPressed = false;
        double dragStartX = 0.0;
        double dragStartY = 0.0;
        double currentX = 0.0;
        double currentY = 0.0;
        static constexpr double DRAG_THRESHOLD = 10.0;
    };

    State m_state;
    std::vector<Point> m_gesturePath;
    PHLMONITORREF m_gestureMonitor;

    void updateSuperKeyState();
    void startGesture();
    void endGesture();
    void forwardPressEvent();
    void forwardReleaseEvent();
    bool shouldStartGesture() const;
};
