#pragma once
#include "Core/Component.h"
#include "Maths/Vector2.h"

enum class EBossState
{
    Phase1Attacking,
    OrbPhase,
    Phase2Attacking,
    Dead
};

class Boss final : public Component
{
public:
    void Update(float _delta_time) override;
    void TakeDamage(int _amount);

    EBossState GetState() const { return state; }
    bool IsInvincible() const { return state == EBossState::OrbPhase; }
    bool IsDead() const { return state == EBossState::Dead; }

    int maxHealth = 100;
    int currentHealth = 100;

    float phase1FireInterval = 2.5f;
    float phase2FireInterval = 1.8f;

    int bulletsPerArc = 7;
    float arcAngleDegrees = 60.f;
    float arcBulletSpeed = 250.f;

    float phase1MoveSpeed = 80.f;
    float phase2MoveSpeed = 160.f;
    float returnToCenterSpeed = 200.f;

    float blinkInterval = 0.15f;

    static bool HasBeenDefeated;

private:
    EBossState state = EBossState::Phase1Attacking;
    float fireTimer = 0.f;

    float moveDirectionX = -1.f;

    int orbsToSpawn = 3;
    bool orbsSpawned = false;

    float blinkTimer = 0.f;
    bool blinkVisible = true;

    void FireArc() const;
    void EnterOrbPhase();
    void SpawnOrbs();
    void CheckOrbsCleared();
    void UpdateMovement(float _delta_time);
    void MoveToCenter(float _delta_time);
    void UpdateBlink(float _delta_time);
    void ApplyVisibility(bool _visible) const;
};