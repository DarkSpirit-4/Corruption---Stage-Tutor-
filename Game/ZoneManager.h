#pragma once
#include "Core/Component.h"
#include "Maths/Vector2.h"

class CorruptionGauge;

enum class EZoneState
{
    Playing,
    Prep, // Petite pause de préparation après que la jauge soit à 0%
    Barrage,
    PostPause // Petite pause finale avant le passage de la prochaine zone ou du boss
};

enum class ECorner // Coin de l'écran depuis lequel un arc de projectiles est tiré
{
    TopLeft,
    TopRight,
    BottomRight,
    BottomLeft
};

class ZoneManager final : public Component
{
public:
    void Update(float _delta_time) override;

    int GetCurrentZone() const { return currentZone; }

    float prepDuration = 5.f;
    float postPauseDuration = 5.f;

    int arcCount = 5;
    float arcInterval = 2.5f;
    int bulletsPerArc = 30;
    float arcBulletSpeed = 260.f;

private:
    CorruptionGauge* gaugeRef = nullptr;

    int currentZone = 1;
    EZoneState state = EZoneState::Playing;
    float timer = 0.f;

    int arcsFired = 0;

    void FireArc(ECorner _corner) const;
    void SpawnBoss() const;
};