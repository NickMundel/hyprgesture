#define WLR_USE_UNSTABLE

#include <hyprland/src/plugins/PluginAPI.hpp>
#include <hyprland/src/Compositor.hpp>
#include <hyprland/src/managers/input/InputManager.hpp>
#include <hyprland/src/managers/SeatManager.hpp>
#include <hyprland/src/managers/PointerManager.hpp>
#include <hyprland/src/managers/HookSystemManager.hpp>
#include <hyprland/src/render/Renderer.hpp>
#include <hyprland/src/desktop/Workspace.hpp>
#include <hyprland/src/devices/IPointer.hpp>
#include <any>
#include <hyprland/src/config/ConfigManager.hpp>
#include "GestureOverlay.hpp"
#include "GestureManager.hpp"

// Global plugin state
HANDLE PHANDLE = nullptr;

// Function hook for renderWorkspace
inline CFunctionHook* g_pRenderWorkspaceHook = nullptr;
typedef void (*origRenderWorkspace)(void*, PHLMONITOR, PHLWORKSPACE, timespec*, const CBox&);

// Gesture manager instance
static std::unique_ptr<GestureManager> g_pGestureManager;

// Hook callback storage
SP<HOOK_CALLBACK_FN> g_pMouseButtonHook;
SP<HOOK_CALLBACK_FN> g_pMouseMoveHook;
SP<HOOK_CALLBACK_FN> g_pKeyboardKeyHook;

// Hook for renderWorkspace - this is where we add our overlay to the render pass
static void hkRenderWorkspace(void* thisptr, PHLMONITOR pMonitor, PHLWORKSPACE pWorkspace, timespec* now, const CBox& geometry) {
    // First, render the workspace normally
    ((origRenderWorkspace)(g_pRenderWorkspaceHook->m_original))(thisptr, pMonitor, pWorkspace, now, geometry);

    if (g_pGestureManager && g_pGestureManager->shouldRender() && g_pGestureManager->getMonitor().lock() == pMonitor) {
        g_pHyprRenderer->m_renderPass.add(makeUnique<CGestureOverlay>(g_pGestureManager.get()));
    }
}

// Event handler wrappers that delegate to GestureManager
void onKeyboardKey(void* self, SCallbackInfo& info, std::any data) {
    if (g_pGestureManager) {
        g_pGestureManager->onKeyboardKey();
    }
}

void onMouseButton(void* self, SCallbackInfo& info, std::any data) {
    try {
        auto event = std::any_cast<IPointer::SButtonEvent>(data);
        if (g_pGestureManager) {
            g_pGestureManager->onMouseButton(info, event);
        }
    } catch (...) {
        // Failed to cast - ignore
    }
}

void onMouseMove(void* self, SCallbackInfo& info, std::any data) {
    try {
        auto pos = std::any_cast<Vector2D>(data);
        if (g_pGestureManager) {
            g_pGestureManager->onMouseMove(info, pos);
        }
    } catch (...) {
        // Failed to cast - ignore
    }
}

// Plugin API version check
APICALL EXPORT std::string PLUGIN_API_VERSION() {
    return HYPRLAND_API_VERSION;
}

// Plugin initialization
APICALL EXPORT PLUGIN_DESCRIPTION_INFO PLUGIN_INIT(HANDLE handle) {
    PHANDLE = handle;

    const std::string HASH = __hyprland_api_get_hash();
    const std::string CLIENT_HASH = __hyprland_api_get_client_hash();

    //TODO: uncomment
    if (HASH != CLIENT_HASH) {
        HyprlandAPI::addNotification(PHANDLE, "[hyprgesture] Version mismatch! Plugin compiled for different Hyprland version.",
                                     CHyprColor{1.0, 0.2, 0.2, 1.0}, 5000);
        throw std::runtime_error("[hyprgesture] Version mismatch");
    }

    HyprlandAPI::addNotification(PHANDLE, "[hyprgesture] Initializing with renderWorkspace hook...", CHyprColor{0.2f, 0.6f, 1.0f, 1.0f}, 5000);

    // Create gesture manager
    g_pGestureManager = std::make_unique<GestureManager>();

    // Hook renderWorkspace function (like hyprexpo does)
    auto FNS = HyprlandAPI::findFunctionsByName(PHANDLE, "renderWorkspace");
    if (FNS.empty()) {
        HyprlandAPI::addNotification(PHANDLE, "[hyprgesture] Failed to find renderWorkspace function!",
                                     CHyprColor{1.0, 0.2, 0.2, 1.0}, 5000);
        throw std::runtime_error("[hyprgesture] No fns for hook renderWorkspace");
    }

    g_pRenderWorkspaceHook = HyprlandAPI::createFunctionHook(PHANDLE, FNS[0].address, (void*)hkRenderWorkspace);

    bool success = g_pRenderWorkspaceHook->hook();
    if (!success) {
        HyprlandAPI::addNotification(PHANDLE, "[hyprgesture] Failed to hook renderWorkspace!",
                                     CHyprColor{1.0, 0.2, 0.2, 1.0}, 5000);
        throw std::runtime_error("[hyprgesture] Failed initializing hooks");
    }

    // Register keyboard hook to track Super key
    g_pKeyboardKeyHook = HyprlandAPI::registerCallbackDynamic(
        PHANDLE,
        "keyboardKey",
        [](void* self, SCallbackInfo& info, std::any data) {
            onKeyboardKey(self, info, data);
        }
    );

    // Register mouse button hook
    g_pMouseButtonHook = HyprlandAPI::registerCallbackDynamic(
        PHANDLE,
        "mouseButton",
        [](void* self, SCallbackInfo& info, std::any data) {
            onMouseButton(self, info, data);
        }
    );

    // Register mouse move hook
    g_pMouseMoveHook = HyprlandAPI::registerCallbackDynamic(
        PHANDLE,
        "mouseMove",
        [](void* self, SCallbackInfo& info, std::any data) {
            onMouseMove(self, info, data);
        }
    );

    HyprlandAPI::addNotification(PHANDLE, "[hyprgesture] Initialized with renderWorkspace hook!", CHyprColor{0.2f, 1.0f, 0.2f, 1.0f}, 5000);

    return PLUGIN_DESCRIPTION_INFO{
        .name = "hyprgesture",
        .description = "Right-click drag gesture detection with visual overlay",
        .author = "nick",
        .version = "1.0.0"
    };
}

// Plugin cleanup
APICALL EXPORT void PLUGIN_EXIT() {
    HyprlandAPI::addNotification(PHANDLE, "[hyprgesture] Unloading...", CHyprColor{1.0f, 0.6f, 0.2f, 1.0f}, 3000);

    // Clear hook pointers
    g_pKeyboardKeyHook.reset();
    g_pMouseButtonHook.reset();
    g_pMouseMoveHook.reset();

    // Destroy gesture manager
    g_pGestureManager.reset();
}
