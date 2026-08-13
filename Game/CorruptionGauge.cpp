#include "CorruptionGauge.h"

void CorruptionGauge::Update(const float _delta_time)
{
    if (reachedZero)
        return;

    value += increasePerSecond * _delta_time;

    if (value > 100.f)
        value = 100.f;
}

void CorruptionGauge::Reduce(const float _amount) // Réduit la jauge d'un montant donné et se bloque à 0% si la valeur 0 est atteinte
{
    if (reachedZero)
        return;

    value -= _amount;

    if (value <= 0.f)
    {
        value = 0.f;
        reachedZero = true;
    }
}

void CorruptionGauge::Reset() // Remet la jauge à 100% et réactive sa progression naturelle quand le joueur entre dans une nouvelle zone
{
    value = 100.f;
    reachedZero = false;
}