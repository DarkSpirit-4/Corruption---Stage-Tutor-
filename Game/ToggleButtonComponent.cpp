#include "ToggleButtonComponent.h"

#include <SFML/Graphics/Rect.hpp>
#include <SFML/Window/Mouse.hpp>

#include "Components/TextLabel.h"
#include "Components/RectangleShapeRenderer.h"
#include "Core/GameObject.h"
#include "Modules/InputModule.h"
#include "Modules/AudioModule.h"
#include "GameSettings.h"
#include "Engine.h"
#include "ModuleManager.h"

void ToggleButtonComponent::Start()
{
    Component::Start();

    label = GetOwner()->GetComponent<TextLabel>();
    renderer = GetOwner()->GetComponent<RectangleShapeRenderer>();

    RefreshVisual();
}

void ToggleButtonComponent::Update(const float _delta_time)
{
    const Maths::Vector2i mouse_pos_i = InputModule::GetMousePosition();
    const sf::Vector2f mouse_pos_f(static_cast<float>(mouse_pos_i.x), static_cast<float>(mouse_pos_i.y));

    const GameObject* owner = GetOwner();
    const sf::Vector2f position(owner->GetPosition().x, owner->GetPosition().y);
    const sf::Vector2f size(owner->GetScale().x, owner->GetScale().y);
    const sf::FloatRect bounds(position, size);

    if (InputModule::GetMouseButtonDown(sf::Mouse::Button::Left) && bounds.contains(mouse_pos_f))
    {
        SetCurrentValue(!GetCurrentValue());
        RefreshVisual();
    }
}

bool ToggleButtonComponent::GetCurrentValue() const
{
    if (toggleType == EToggleType::Sound)
    {
        if (AudioModule* audio = Engine::GetInstance()->GetModuleManager()->GetModule<AudioModule>())
            return !audio->IsMuted();
        return true;
    }

    return GameSettings::vibrationsEnabled;
}

void ToggleButtonComponent::SetCurrentValue(const bool _value) const
{
    if (toggleType == EToggleType::Sound)
    {
        if (AudioModule* audio = Engine::GetInstance()->GetModuleManager()->GetModule<AudioModule>())
            audio->SetMuted(!_value);
    }
    else
    {
        GameSettings::vibrationsEnabled = _value;
    }
}

void ToggleButtonComponent::RefreshVisual()
{
    const bool value = GetCurrentValue();
    const std::string base = (toggleType == EToggleType::Sound) ? "Son : " : "Vibrations : ";

    if (label)
        label->text = base + (value ? "ON" : "OFF");

    if (renderer)
        renderer->SetColor(value ? sf::Color(0, 150, 80) : sf::Color(120, 30, 30));
}