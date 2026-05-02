#pragma once

#include "Core/Component.h"
#include "Core/GameObject.h"
#include "Maths/Vector2.h"

namespace TowerDefense2 {

    class BulletT : public Component {
    public:
        void Initialize(GameObject* _target, int _damage, float _speed);

        void Update(float _dt) override;

    private:
        GameObject* m_target = nullptr;
        int m_damage = 1;
        float m_speed = 600.f;
    };

}