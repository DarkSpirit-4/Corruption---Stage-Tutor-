#include "Modules/WindowModule.h"

#include <algorithm>
#include <cstdlib>

#include <SFML/Window/Event.hpp>

#include "Engine.h"
#include "ModuleManager.h"
#include "Modules/TimeModule.h"

void WindowModule::Awake()
{
    Module::Awake();

    window = new sf::RenderWindow(sf::VideoMode({1000, 650}), "SFML Discovery Engine");

    baseViewCenter = window->getView().getCenter();
    baseViewSize = window->getView().getSize();
}

void WindowModule::Update()
{
    Module::Update();

    if (!window)
        return;

    const TimeModule* time_module = moduleManager->GetModule<TimeModule>();
    const float delta_time = time_module ? time_module->GetDeltaTime() : 0.f;

    // Zoom : interpolation douce vers la valeur cible
    if (zoomLerpTimer < zoomLerpDuration)
    {
        zoomLerpTimer += delta_time;
        const float t = (zoomLerpDuration > 0.f) ? std::min(zoomLerpTimer / zoomLerpDuration, 1.f) : 1.f;
        currentZoomScale = zoomStartScale + (targetZoomScale - zoomStartScale) * t;
    }
    else
    {
        currentZoomScale = targetZoomScale;
    }

    // Shake : décalage aléatoire temporaire du centre
    sf::Vector2f shake_offset(0.f, 0.f);

    if (isShaking)
    {
        shakeTimer -= delta_time;

        if (shakeTimer <= 0.f)
        {
            isShaking = false;
        }
        else
        {
            const float random_x = (static_cast<float>(std::rand()) / static_cast<float>(RAND_MAX)) * 2.f - 1.f;
            const float random_y = (static_cast<float>(std::rand()) / static_cast<float>(RAND_MAX)) * 2.f - 1.f;
            shake_offset = sf::Vector2f(random_x, random_y) * shakeIntensity;
        }
    }

    const sf::Vector2f center = baseViewCenter + shake_offset;
    const sf::Vector2f size = baseViewSize * currentZoomScale;

    window->setView(sf::View(center, size));
}

void WindowModule::PreRender()
{
    Module::PreRender();

    window->clear(sf::Color::Black);
}

void WindowModule::Present()
{
    Module::Present();

    window->display();
}

void WindowModule::Destroy()
{
    Module::Destroy();

    window->close();
}

Maths::Vector2u WindowModule::GetSize() const
{
    return static_cast<Maths::Vector2u>(window->getSize());
}

void WindowModule::SetSize(const Maths::Vector2u _size)
{
    window->setSize(sf::Vector2u(_size.x, _size.y));

    const sf::View new_view(sf::FloatRect(
        { 0.f, 0.f },
        { static_cast<float>(_size.x), static_cast<float>(_size.y) }
    ));

    window->setView(new_view);

    // Recentre les bases pour que shake/zoom repartent d'une référence propre après un changement de taille
    baseViewCenter = new_view.getCenter();
    baseViewSize = new_view.getSize();

    currentZoomScale = 1.f;
    zoomStartScale = 1.f;
    targetZoomScale = 1.f;
    zoomLerpDuration = 0.f;
    zoomLerpTimer = 0.f;

    isShaking = false;
}

void WindowModule::SetTitle(const std::string& _title) const
{
    window->setTitle(_title);
}

void WindowModule::TriggerShake(const float _intensity, const float _duration)
{
    isShaking = true;
    shakeIntensity = _intensity;
    shakeTimer = _duration;
}

void WindowModule::TriggerZoom(const float _targetZoomScale, const float _duration)
{
    zoomStartScale = currentZoomScale;
    targetZoomScale = _targetZoomScale;
    zoomLerpDuration = _duration;
    zoomLerpTimer = 0.f;
}