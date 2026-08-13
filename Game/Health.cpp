#include "Health.h"

#include "Core/GameObject.h"
#include "Components/SpriteRenderer.h"
#include "Components/RectangleShapeRenderer.h"
#include "Modules/AudioModule.h"
#include "Modules/WindowModule.h"
#include "Engine.h"
#include "ModuleManager.h"

void Health::Update(const float _delta_time) // Gère les points de vie du joueur, l'invincibilité temporaire et le visuel de celle-ci
{
    if (!invincible)
        return;

    invincibleTimer -= _delta_time;

    if (blinkEnabled)
    {
        blinkTimer += _delta_time;

        if (blinkTimer >= blinkInterval)
        {
            blinkTimer = 0.f;
            visible = !visible;
            ApplyVisibility(visible);
        }
    }

    if (invincibleTimer <= 0.f)
    {
        invincible = false;
        ApplyVisibility(true);
    }
}

void Health::TakeDamage(const int _amount) // Inflige des dégâts au joueur, joue le son / shake et déclenche l'invincibilité
{
    if (invincible || IsDead())
        return;

    currentHealth -= _amount;
    if (currentHealth < 0)
        currentHealth = 0;

    ModuleManager* module_manager = Engine::GetInstance()->GetModuleManager();

    if (AudioModule* audio = module_manager->GetModule<AudioModule>())
    {
        audio->PlaySound("Hurt.wav", 50.f);
    }

    if (WindowModule* window_module = module_manager->GetModule<WindowModule>())
    {
        window_module->TriggerShake(5.f, 0.2f);
    }

    TriggerInvincibility(invincibilityDuration, true);

}

void Health::TriggerInvincibility(const float _duration, const bool _blink)
{
    if (IsDead())
        return;

    invincible = true;
    invincibleTimer = _duration;
    blinkEnabled = _blink;
    blinkTimer = 0.f;

    if (_blink)
    {
        visible = false;
        ApplyVisibility(false);
    }
    else
    {
        const unsigned char alpha = 130;

        if (auto* sprite = GetOwner()->GetComponent<SpriteRenderer>())
            sprite->color.a = alpha;
        else if (auto* rect = GetOwner()->GetComponent<RectangleShapeRenderer>())
        {
            sf::Color c = sf::Color::White;
            c.a = alpha;
            rect->SetColor(c);
        }
    }
}

void Health::ApplyVisibility(const bool _visible) const
{
    const GameObject* owner = GetOwner();
    if (!owner)
        return;

    const unsigned char alpha = _visible ? 255 : 60;

    if (auto* sprite = const_cast<GameObject*>(owner)->GetComponent<SpriteRenderer>())
    {
        sprite->color.a = alpha;
    }
    else if (auto* rect = const_cast<GameObject*>(owner)->GetComponent<RectangleShapeRenderer>())
    {
        sf::Color c = sf::Color::White;
        c.a = alpha;
        rect->SetColor(c);
    }
}

void Health::Heal(const int _amount)
{
    if (IsDead())
        return;

    currentHealth += _amount;

    if (currentHealth > maxHealth)
        currentHealth = maxHealth;
}