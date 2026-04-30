#pragma once
#include "Core/Component.h"

enum class ButtonTarget { TowerDefense, BulletHell, Match3, BulletHell2, TowerDefense2, Clicker2, Clicker, TopDown };

class ButtonComponent : public Component
{
public:
    void Update(float dt) override;
    void OnClick();

    ButtonTarget target = ButtonTarget::TowerDefense;

    sf::FloatRect bounds;
};