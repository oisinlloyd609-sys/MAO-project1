// Areas.cpp
// Team MAO
// Explorable areas: Whispering Forest, Echoing Caves and the Old Dungeon.
#include "Areas.h"
#include "Combat.h"
#include "Dungeon.h"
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
    }
}

// ---------- Dungeon (uses Dungeon.h room generator) ----------

// Rewards for a won fight, including level-ups.
static void claimVictory(Player& player, Progress& prog, const Enemy& foe) {
    int gold = foe.goldDrop();
    int xp = foe.xpDrop();
    player.addGold(gold);
    prog.totalGold += gold;
    prog.totalXp += xp;
    ++prog.defeated;
    player.restoreMana();

    cout << "\n" << foe.name() << " is defeated! It drops " << gold
              << " gold and " << xp << " XP.\n"
              << "Your " << player.resource() << " is restored.\n";

    int levelsGained = player.addXp(xp);
    if (levelsGained > 0) {
        cout << "\n*** LEVEL UP! " << player.name() << " is now level "
                  << player.level() << "! (+" << levelsGained * Player::kStatPointsPerLevel
                  << " stat points) ***\n";
        spendStatPoints(player);
    }
}

// Walk through 5 rooms (entrance, 3 random, boss); the last one holds the boss.
// Returns false if the player died.
bool exploreDungeon(Player& player, Progress& prog) {
    cout << "\nYou push open the heavy door of the old dungeon...\n";

    Dungeon dungeon;
    vector<bool> cleared(Dungeon::ROOM_COUNT, false);

    while (true) {
        dungeon.describeCurrentRoom();
        int idx = dungeon.getCurrentIndex();
        RoomType type = dungeon.getCurrentRoom().type;

        if (!cleared[idx]) {
            cleared[idx] = true;
            switch (type) {
                case RoomType::COMBAT: {
                    int lvl = max(1, player.level());
                    if (lvl % 5 == 0) --lvl;  // keep ordinary rooms from spawning bosses
                    Enemy foe = Enemy::generate(lvl);
                    cout << foe.name() << " attacks!\n";
                    if (!runBattle(player, foe)) return false;
                    claimVictory(player, prog, foe);
                    break;
                }
                case RoomType::TRAP: {
                    int dmg = player.takeDamage(4 + 2 * player.level(), true);
                    cout << "You trigger a trap and take " << dmg << " damage!\n";
                    if (!player.isAlive()) return false;
                    break;
                }
                case RoomType::REST: {
                    int healed = player.heal(player.maxHp() / 2);
                    player.restoreMana();
                    cout << "You rest by the fire and recover " << healed
                              << " HP. Your " << player.resource() << " is restored.\n";
                    break;
                }
                case RoomType::TREASURE: {
                    int gold = randRange(40, 70) + 10 * player.level();
                    player.addGold(gold);
                    prog.totalGold += gold;
                    cout << "You open the chests and find " << gold << " gold!\n";
                    break;
                }
                case RoomType::BOSS: {
                    int bossLevel = ((player.level() + 4) / 5) * 5;  // always a multiple of 5
                    Enemy boss = Enemy::generate(bossLevel);
                    cout << "\n##############################\n"
                              << boss.name() << " stands before you!\n"
                              << "##############################\n";
                    if (!runBattle(player, boss)) return false;
                    claimVictory(player, prog, boss);
                    cout << "\n*** DUNGEON CLEARED! You climb back out to Oakhaven. ***\n";
                    return true;
                }
                default:
                    break;  // entrance / empty rooms
            }
        }

        cout << "\nWhat now?\n"
                  << "  1) Move deeper\n"
                  << "  2) Go back a room\n"
                  << "  3) View map\n"
                  << "  4) Leave the dungeon\n";
        switch (readChoice(1, 4)) {
            case 1:
                if (!dungeon.moveForward()) cout << "There is no way further.\n";
                break;
            case 2:
                if (!dungeon.moveBack()) cout << "You are already at the entrance.\n";
                break;
            case 3:
                dungeon.showMap();
                break;
            case 4:
                cout << "\nYou retreat to the surface.\n";
                return true;
        }
    }
}
