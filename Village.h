// Village.h
// Team MAO
// Village of Oakhaven: shop, tavern and stat-point spending.
#ifndef VILLAGE_H
#define VILLAGE_H

#include "Player.h"
#include <string>

// Permanent upgrades get more expensive each time you buy them.
// Weapon tiers apply pure damage scalar multipliers.
struct ShopState {
    int attackBought = 0;
    int defenseBought = 0;
    int vitalityBought = 0;
    int manaBought = 0;
    int weaponTier = 0;  // 0 = none, 1 = 1.2x, 2 = 1.45x, 3 = 1.75x

    int potionPrice() const { return 25; }
    int fullHealPrice() const { return 40; }
    int attackPrice() const { return 50 + 20 * attackBought; }
    int defensePrice() const { return 45 + 20 * defenseBought; }
    int vitalityPrice() const { return 40 + 15 * vitalityBought; }
    int manaPrice() const { return 30 + 10 * manaBought; }

    int weaponPrice() const {
        if (weaponTier == 0) return 75;
        if (weaponTier == 1) return 140;
        if (weaponTier == 2) return 240;
        return 0;
    }
    double nextWeaponMult() const {
        if (weaponTier == 0) return 1.20;
        if (weaponTier == 1) return 1.45;
        return 1.75;
    }
    std::string nextWeaponLabel() const {
        if (weaponTier == 0) return "Iron Edge (1.20x DMG scalar)";
        if (weaponTier == 1) return "Steel Forging (1.45x DMG scalar)";
        if (weaponTier == 2) return "Mythril Tempering (1.75x DMG scalar)";
        return "Weapon Mastered (1.75x MAX)";
    }
};

void runShop(Player& player, ShopState& shop);
void runTavern(Player& player);
void spendStatPoints(Player& player);

#endif
