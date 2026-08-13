#pragma once

#include <SFML/Graphics/RenderWindow.hpp>

#include <Core/Module.h>

#include "Maths/Vector2.h"

class WindowModule final : public Module
{
public:
    sf::RenderWindow* GetWindow() const
    {
        return window;
    }

    void Awake() override;
    void Update() override;
    void PreRender() override;
    void Present() override;
    void Destroy() override;

    Maths::Vector2u GetSize() const;
    void SetSize(Maths::Vector2u _size);

    void SetTitle(const std::string& _title) const;

    void TriggerShake(float _intensity, float _duration);
    void TriggerZoom(float _targetZoomScale, float _duration);

private:
    sf::RenderWindow* window = nullptr;

    sf::Vector2f baseViewCenter;
    sf::Vector2f baseViewSize;

    bool isShaking = false;
    float shakeIntensity = 0.f;
    float shakeTimer = 0.f;

    float currentZoomScale = 1.f;
    float zoomStartScale = 1.f;
    float targetZoomScale = 1.f;
    float zoomLerpDuration = 0.f;
    float zoomLerpTimer = 0.f;
};