#pragma once
#include "Core/Component.h"

enum class EToggleType
{
    Sound,
    Vibrations
};

class TextLabel;
class RectangleShapeRenderer;

class ToggleButtonComponent final : public Component
{
public:
    void Start() override;
    void Update(float _delta_time) override;

    EToggleType toggleType = EToggleType::Sound;

private:
    TextLabel* label = nullptr;
    RectangleShapeRenderer* renderer = nullptr;

    void RefreshVisual();
    bool GetCurrentValue() const;
    void SetCurrentValue(bool _value) const;
};