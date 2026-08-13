#include "Shooter.h"
#include "Bullet.h"

#include <SFML/Window/Mouse.hpp>

#include "Core/GameObject.h"
#include "Core/Scene.h"
#include "Components/SquareCollider.h"
#include "Components/RectangleShapeRenderer.h"
#include "Modules/InputModule.h"
#include "Modules/SceneModule.h"
#include "Modules/AudioModule.h"
#include "Engine.h"
#include "ModuleManager.h"

void Shooter::Update(const float _delta_time) // Permet au joueur de tirer des projectiles en direction du curseur
{
    timer += _delta_time;

    if (!InputModule::GetMouseButton(sf::Mouse::Button::Left) || timer < fireRate)
        return;

    GameObject* owner = GetOwner();
    if (!owner)
        return;

    timer = 0.f;

    const Maths::Vector2f position = owner->GetPosition();

    const Maths::Vector2f mouse(
        static_cast<float>(InputModule::GetMousePosition().x),
        static_cast<float>(InputModule::GetMousePosition().y)
    );

    Maths::Vector2f direction = mouse - position;
    const float length = direction.Magnitude();

    if (length > 0.1f)
        direction = direction / length;
    else
        direction = Maths::Vector2f(0.f, -1.f);

    ModuleManager* module_manager = Engine::GetInstance()->GetModuleManager();
    SceneModule* scene_module = module_manager->GetModule<SceneModule>();
    if (!scene_module)
        return;

    Scene* scene = scene_module->GetSceneByName("GameScene");
    if (!scene)
        return;

    if (GameObject* bullet = scene->CreateGameObject("PlayerBullet"))
    {
        bullet->SetPosition(position);

        auto* b = bullet->CreateComponent<Bullet>();
        b->direction = direction;
        b->speed = 800.f;
        b->isEnemy = false;

        auto* renderer = bullet->CreateComponent<RectangleShapeRenderer>();
        renderer->SetColor(sf::Color::Cyan);
        renderer->SetSize(Maths::Vector2f(1.f, 1.f));

        auto* col = bullet->CreateComponent<SquareCollider>();
        col->SetWidth(10.f);
        col->SetHeight(10.f);

        bullet->SetScale(Maths::Vector2f(10.f, 10.f));
    }

    // Son de tir
    if (AudioModule* audio = module_manager->GetModule<AudioModule>())
    {
        Logger::Log(ELogLevel::Debug, "Tentative de lecture du son de tir");
        audio->PlaySound("tir.wav", 60.f);
    }
    else
    {
        Logger::Log(ELogLevel::Error, "AudioModule introuvable !");
    }
}