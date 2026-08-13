#include "Components/SquareCollider.h"

#include <cmath>

#include <imgui.h>

#include "Core/GameObject.h"
#include "Maths/Vector2.h"

bool SquareCollider::IsColliding(const SquareCollider& _collider_a, const SquareCollider& _collider_b)
{
    const Maths::Vector2f position_a = _collider_a.GetOwner()->GetPosition();
    const Maths::Vector2f position_b = _collider_b.GetOwner()->GetPosition();

    const float half_width_a = _collider_a.GetWidth() * 0.5f;
    const float half_height_a = _collider_a.GetHeight() * 0.5f;
    const float half_width_b = _collider_b.GetWidth() * 0.5f;
    const float half_height_b = _collider_b.GetHeight() * 0.5f;

    return std::abs(position_a.x - position_b.x) < (half_width_a + half_width_b) &&
        std::abs(position_a.y - position_b.y) < (half_height_a + half_height_b);
}

void SquareCollider::OnDebug()
{
    Component::OnDebug();

    const GameObject* owner = GetOwner();
    if (!owner)
        return;

    const Maths::Vector2f position = owner->GetPosition();
    const float half_width = width * 0.5f;
    const float half_height = height * 0.5f;

    const ImVec2 min(position.x - half_width, position.y - half_height);
    const ImVec2 max(position.x + half_width, position.y + half_height);

   /* ImGui::GetBackgroundDrawList()->AddRect(min, max, IM_COL32(0, 255, 0, 255), 0.f, 0, 2.f);*/
}