// Village.cpp
// Team MAO
// Oakhaven village: general store, tavern and stat-point spending.
#include "Village.h"
#include <algorithm>
#include <iomanip>
#include <iostream>
#include <vector>

using namespace std;

// ---------- Village: shop & tavern ----------

void runShop(Player& player, ShopState& shop) {
    clearScreen();
    cout << "\n==============================\n"
              << "    OAKHAVEN GENERAL STORE\n"
              << "==============================\n"
              << "\"Welcome, traveler! Take a look.\"\n";

    while (true) {
        cout << "\n";
        player.printStats();
        player.printStatus();
        cout << "\n\n"
                  << "  1) Potion                               " << shop.potionPrice()   << "g\n"
                  << "  2) Full Heal                            " << shop.fullHealPrice() << "g\n"
                  << "  3) Sharpen Weapon                       " << shop.attackPrice()   << "g\n"
                  << "  4) Reinforce Armor                      " << shop.defensePrice()  << "g\n"
                  << "  5) Vitality                             " << shop.vitalityPrice() << "g\n"
                  << "  6) Focus Crystal (+10 Max " << player.resource() << ")  "
                  << string(max<int>(0, 11 - static_cast<int>(player.resource().size())), ' ')
                  << shop.manaPrice() << "g\n"
                  << "  7) " << shop.nextWeaponLabel()
                  << string(max<int>(0, 37 - static_cast<int>(shop.nextWeaponLabel().size())), ' ')
                  << (shop.weaponTier < 3 ? to_string(shop.weaponPrice()) + "g" : "SOLD OUT") << "\n"
                  << "  8) Leave the shop\n";

        int choice = readChoice(1, 8);
        if (choice == 8) return;

        if (choice == 7 && shop.weaponTier >= 3) {
            cout << "Your weapon is already tempered to perfection!\n";
            continue;
        }

        int price = 0;
        switch (choice) {
            case 1: price = shop.potionPrice();   break;
            case 2: price = shop.fullHealPrice(); break;
            case 3: price = shop.attackPrice();   break;
            case 4: price = shop.defensePrice();  break;
            case 5: price = shop.vitalityPrice(); break;
            case 6: price = shop.manaPrice();     break;
            case 7: price = shop.weaponPrice();   break;
        }

        if (choice == 2 && player.hp() == player.maxHp()) {
            cout << "You're already at full health!\n";
            continue;
        }
        if (!player.spendGold(price)) {
            cout << "Not enough gold!\n";
            continue;
        }

        switch (choice) {
            case 1:
                player.addPotion();
                cout << "You bought a potion.\n";
                break;
            case 2:
                player.heal(player.maxHp());
                cout << "You feel fully restored.\n";
                break;
            case 3:
                player.increaseAttack(3);
                ++shop.attackBought;
                cout << "ATK is now " << player.attackStat() << ".\n";
                break;
            case 4:
                player.increaseDefense(2);
                ++shop.defenseBought;
                cout << "DEF is now " << player.defenseStat() << ".\n";
                break;
            case 5:
                player.increaseMaxHp(20);
                ++shop.vitalityBought;
                cout << "Max HP is now " << player.maxHp() << ".\n";
                break;
            case 6:
                player.increaseMaxMana(10);
                ++shop.manaBought;
                cout << "Your " << player.resource() << " pool grows.\n";
                break;
            case 7: {
                double newMult = shop.nextWeaponMult();
                player.setDamageMult(newMult);
                ++shop.weaponTier;
                cout << "Your weapon is upgraded! All damage now scales by "
                          << fixed << setprecision(2) << newMult << "x.\n";
                break;
            }
        }
    }
}

void runTavern(Player& player) {
    static const vector<string> rumors = {
        "\"I've heard that powerful monsters are atracted to fighting.\"",
        "\"Something has moved into the Echoing Caves,\ntheyve been taking sheep and cows by the herd must be something large or a group of things.\"",
        "\"The store keeper is quite the smith i had him sharpen my axe and it cleaved through my firewood.\"",
        "\"I've seen lights at night at the ruins something is there probaly taking the old treasure thats there.\""};

    clearScreen();
    cout << "\n==============================\n"
              << "    THE RUSTY DRAGON TAVERN\n"
              << "==============================\n"
              << "\"Pull up a chair by the hearth, friend.\"\n";

    while (true) {
        cout << "\n";
        player.printStatus();
        cout << "\n\n"
                  << "  1) Rent a room (Full HP & " << player.resource() << ")     15g\n"
                  << "  2) Listen to local rumors\n"
                  << "  3) Leave the tavern\n";

        int choice = readChoice(1, 3);
        if (choice == 3) return;

        if (choice == 1) {
            if (!player.spendGold(15)) {
                cout << "Not enough gold!\n";
                continue;
            }
            player.heal(player.maxHp());
            player.restoreMana();
            cout << "You sleep soundly and wake up completely refreshed!\n";
        } else {
            const string& line = rumors[randRange(0, static_cast<int>(rumors.size()) - 1)];
            cout << "A patron leans in: " << line << "\n";
        }
    }
}

// ---------- Level-up: stat points ----------

// Lets the player spend unspent stat points. Can be left early; points are kept.
void spendStatPoints(Player& player) {
    if (player.statPoints() == 0) {
        cout << "You have no stat points to spend.\n";
        return;
    }

    while (player.statPoints() > 0) {
        cout << "\n--- Level " << player.level() << ": "
                  << player.statPoints() << " stat point(s) available ---\n";
        player.printStats();
        cout << "  1) Vitality  (+10 Max HP)\n"
                  << "  2) Strength  (+2 ATK)\n"
                  << "  3) Toughness (+1 DEF)\n"
                  << "  4) Focus     (+5 Max " << player.resource() << ")\n"
                  << "  5) Save the remaining points for later\n";

        int choice = readChoice(1, 5);
        if (choice == 5) return;

        player.spendStatPoint();
        switch (choice) {
            case 1:
                player.increaseMaxHp(10);
                cout << "Max HP is now " << player.maxHp() << ".\n";
                break;
            case 2:
                player.increaseAttack(2);
                cout << "ATK is now " << player.attackStat() << ".\n";
                break;
            case 3:
                player.increaseDefense(1);
                cout << "DEF is now " << player.defenseStat() << ".\n";
                break;
            case 4:
                player.increaseMaxMana(5);
                cout << "Your " << player.resource() << " pool grows.\n";
                break;
        }
    }
    cout << "\nAll stat points spent.\n";
}
