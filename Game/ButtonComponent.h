#pragma once
#include "Core/Component.h"

enum class ButtonTarget
{
    Play,
    Options,
    Quit,
    BackToMenu
};

class ButtonComponent : public Component
{
public:
    void Update(float _delta_time) override;
    void OnClick();

    ButtonTarget target = ButtonTarget::Play;
};