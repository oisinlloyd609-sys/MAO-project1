// Areas.cpp
// Team MAO
// Explorable areas: Whispering Forest, Echoing Caves.
#include "Areas.h"
#include "Combat.h"
#include "Village.h"
#include <algorithm>
#include <iostream>
#include <vector>

using namespace std;

// ---------- Combat areas: Forest & Caves ----------

// Random non-combat encounters between waves. Returns false if a trap kills the player.
static bool triggerForestEvent(Player& player, Progress& prog) {
    int event = randRange(1, 3);
    cout << "\n*** Forest Encounter ***\n";

    if (event == 1) {
        cout << "You find a moss-covered shrine bubbling with clear spring water.\n"
                  << "  1) Drink from the spring (+25 HP)\n"
                  << "  2) Leave it alone\n";
        if (readChoice(1, 2) == 1) {
            int healed = player.heal(25);
            cout << "Cool water restores " << healed << " HP!\n";
        }
    } else if (event == 2) {
        cout << "A hooded peddler steps from behind an oak, offering a cheap potion for 15g.\n"
                  << "  1) Buy potion (15g)\n"
                  << "  2) Decline\n";
        if (readChoice(1, 2) == 1) {
            if (player.spendGold(15)) {
                player.addPotion();
                cout << "You pocket the potion.\n";
            } else {
                cout << "You don't have enough gold.\n";
            }
        }
    } else {
        cout << "An ironbound chest sits half-buried in the roots.\n"
                  << "  1) Pry it open\n"
                  << "  2) Walk away\n";
        if (readChoice(1, 2) == 1) {
            if (randRange(1, 100) <= 75) {
                int foundGold = randRange(15, 30) + 3 * prog.wave;
                player.addGold(foundGold);
                prog.totalGold += foundGold;
                cout << "Jackpot! You find " << foundGold << " gold inside.\n";
            } else {
                int trapDmg = player.takeDamage(8 + 2 * prog.wave, true);
                cout << "A poison needle snaps out! You take " << trapDmg << " damage.\n";
            }
        }
    }
    return player.isAlive();
}

// Fights enemies in the forest until the player returns to the village.
// Returns false if the player died.
bool exploreForest(Player& player, Progress& prog) {
    cout << "\nYou step beneath the canopy of the Whispering Forest...\n";

    while (true) {
        Enemy enemy = Enemy::generate(prog.wave);
        cout << "\n##############################\n"
                  << "Enemy #" << prog.wave << ": " << enemy.name() << " emerges from the trees!\n"
                  << "##############################\n";

        if (!runBattle(player, enemy)) return false;

        int gold = enemy.goldDrop();
        int xp = enemy.xpDrop();
        player.addGold(gold);
        prog.totalGold += gold;
        prog.totalXp += xp;
        ++prog.defeated;
        ++prog.wave;
        player.restoreMana();

        cout << "\n" << enemy.name() << " is defeated! It drops " << gold
                  << " gold and " << xp << " XP.\n"
                  << "Your " << player.resource() << " is restored.\n";

        int levelsGained = player.addXp(xp);
        if (levelsGained > 0) {
            cout << "\n*** LEVEL UP! " << player.name() << " is now level "
                      << player.level() << "! (+" << levelsGained * Player::kStatPointsPerLevel
                      << " stat points) ***\n";
            spendStatPoints(player);
        }

        cout << "\nWhat now?\n"
                  << "  1) Press deeper into the forest\n"
                  << "  2) Return to the village\n";
        if (readChoice(1, 2) == 2) {
            cout << "\nYou make your way back to Oakhaven.\n";
            return true;
        }
        clearScreen();

        // 30% chance for a random encounter before the next fight.
        if (randRange(1, 100) <= 30) {
            if (!triggerForestEvent(player, prog)) return false;
        }
    }
}

// Mid-game cave zone populated by trolls. Returns false if the player died.
bool exploreCaves(Player& player, Progress& prog) {
    cout << "\nYou light a torch and descend into the damp Echoing Caves...\n";

    while (true) {
        Enemy troll = Enemy::generateCaveTroll(prog.caveWave);
        cout << "\n==============================\n"
                  << "Cave Troll #" << prog.caveWave << ": " << troll.name()
                  << " lumbers out of the dark!\n"
                  << "==============================\n";

        if (!runBattle(player, troll)) return false;

        int gold = troll.goldDrop();
        int xp = troll.xpDrop();
        player.addGold(gold);
        prog.totalGold += gold;
        prog.totalXp += xp;
        ++prog.defeated;
        ++prog.caveWave;
        player.restoreMana();

        cout << "\n" << troll.name() << " crashes to the cavern floor! It drops "
                  << gold << " gold and " << xp << " XP.\n"
                  << "Your " << player.resource() << " is restored.\n";

        int levelsGained = player.addXp(xp);
        if (levelsGained > 0) {
            cout << "\n*** LEVEL UP! " << player.name() << " is now level "
                      << player.level() << "! (+" << levelsGained * Player::kStatPointsPerLevel
                      << " stat points) ***\n";
            spendStatPoints(player);
        }

        cout << "\nWhat now?\n"
                  << "  1) Venture deeper into the caves\n"
                  << "  2) Climb back out to Oakhaven\n";
        if (readChoice(1, 2) == 2) {
            cout << "\nYou return to the daylight of Oakhaven.\n";
            return true;
        }
        clearScreen();
    }
}
