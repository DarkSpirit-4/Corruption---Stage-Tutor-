#include "BH2_Shooter.h"
#include "BH2_Bullet.h"
#include "Core/GameObject.h"
#include "Engine.h"
#include "Modules/SceneModule.h"
#include "Components/SquareCollider.h"
#include "Components/RectangleShapeRenderer.h"

namespace BulletHell2 {

    void BH2_Shooter::Update(float deltaTime)
    {
        timer += deltaTime;

        if (!InputModule::GetMouseButton(sf::Mouse::Button::Left) || timer < fireRate)
            return;

        GameObject* owner = GetOwner();
        if (!owner) return;
        timer = 0.0f;

        auto pos = owner->GetPosition();

        Maths::Vector2f mouse(
            static_cast<float>(InputModule::GetMousePosition().x),
            static_cast<float>(InputModule::GetMousePosition().y)
        );
        Maths::Vector2f dir = mouse - pos;
        float len = dir.Magnitude();
        if (len > 0.1f)
            dir = dir / len;
        else
            dir = Maths::Vector2f(0.0f, -1.0f);

        SceneModule* sceneModule = Engine::GetInstance()->GetModuleManager()->GetModule<SceneModule>();
        if (!sceneModule) return;
        Scene* scene = sceneModule->GetSceneByName("BulletHell2");
        if (!scene) return;

        GameObject* bullet = scene->CreateGameObject("PlayerBullet");
        if (bullet)
        {
            bullet->SetPosition(pos);
            auto* b = bullet->CreateComponent<BH2_Bullet>();
            if (b) {
                b->direction = dir;
                b->speed = 800.0f;
                b->isEnemy = false;
            }
            auto* renderer = bullet->CreateComponent<RectangleShapeRenderer>();
            if (renderer) {
                renderer->SetColor(sf::Color::Yellow);
                renderer->SetSize(Maths::Vector2f(10.f, 10.f));
            }
            auto* col = bullet->CreateComponent<SquareCollider>();
            if (col) {
                col->SetWidth(10.0f);
                col->SetHeight(10.0f);
            }
        }
    }

} // namespace BulletHell2
