#pragma once
#include "Maths/Vector2.h"
#include <string>

namespace TopDown {

    enum class WeaponType { Pistol, Shotgun, MachineGun };

    struct TDSWeapon
    {
        WeaponType  type = WeaponType::Pistol;
        std::string name = "Pistolet";
        int         maxAmmo = 12;
        int         currentAmmo = 12;
        float       fireRate = 0.3f;
        float       reloadTime = 1.5f;
        float       bulletSpeed = 800.f;
        float       damage = 1.f;
        int         pellets = 1;     // nombre de balles par tir (shotgun)
        float       spread = 0.f;   // degrés d'écart entre les balles

        bool IsEmpty()    const { return currentAmmo <= 0; }
        bool NeedsReload()const { return currentAmmo <= 0; }

        static TDSWeapon MakePistol()
        {
            TDSWeapon w;
            w.type = WeaponType::Pistol;
            w.name = "Pistolet";
            w.maxAmmo = 12;
            w.currentAmmo = 12;
            w.fireRate = 0.3f;
            w.reloadTime = 1.2f;
            w.bulletSpeed = 800.f;
            w.damage = 1.f;
            w.pellets = 1;
            w.spread = 0.f;
            return w;
        }

        static TDSWeapon MakeShotgun()
        {
            TDSWeapon w;
            w.type = WeaponType::Shotgun;
            w.name = "Shotgun";
            w.maxAmmo = 6;
            w.currentAmmo = 6;
            w.fireRate = 0.8f;
            w.reloadTime = 2.0f;
            w.bulletSpeed = 600.f;
            w.damage = 0.7f;
            w.pellets = 5;
            w.spread = 12.f;
            return w;
        }

        static TDSWeapon MakeMachineGun()
        {
            TDSWeapon w;
            w.type = WeaponType::MachineGun;
            w.name = "Mitrailleuse";
            w.maxAmmo = 30;
            w.currentAmmo = 30;
            w.fireRate = 0.08f;
            w.reloadTime = 2.5f;
            w.bulletSpeed = 900.f;
            w.damage = 0.6f;
            w.pellets = 1;
            w.spread = 4.f;
            return w;
        }
    };

}