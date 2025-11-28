#pragma once

#include <hyprland/src/render/pass/PassElement.hpp>

class GestureManager;

class CGestureOverlay : public IPassElement {
  public:
    CGestureOverlay(GestureManager* manager);
    virtual ~CGestureOverlay() = default;

    virtual void                draw(const CRegion& damage) override;
    virtual bool                needsLiveBlur() override;
    virtual bool                needsPrecomputeBlur() override;
    virtual std::optional<CBox> boundingBox() override;
    virtual CRegion             opaqueRegion() override;
    virtual const char*         passName() override {
        return "CGestureOverlay";
    }

private:
    GestureManager* m_manager;
};
