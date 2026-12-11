// Combat.cpp
// Team MAO
#include "Combat.h"
#include "Dungeon.h"
#include <algorithm>
#include <iomanip>
#include <iostream>
#include <vector>

using namespace std;

// ---------- Abilities in combat ----------

// Returns true if the ability was used (and so the turn is spent).
bool castAbility(Player& player, Enemy& enemy, const Ability& a) {
    if (!player.canAfford(a.cost)) {
        cout << "Not enough " << player.resource() << "!\n";
        return false;
    }

    switch (a.id) {
        case AbilityId::PowerStrike: {
            player.spendMana(a.cost);
            int dmg = enemy.takeDamage(static_cast<int>(player.rollAttack() * 2.0));
            cout << player.name() << " unleashes a Power Strike on "
                      << enemy.name() << " for " << dmg << " damage!\n";
            return true;
        }
        case AbilityId::ShieldBash: {
            player.spendMana(a.cost);
            int dmg = enemy.takeDamage(static_cast<int>(player.rollAttack() * 1.2));
            cout << player.name() << " bashes " << enemy.name()
                      << " with a shield for " << dmg << " damage!\n";
            if (enemy.isAlive() && randRange(1, 100) <= 60) {
                enemy.stun();
                cout << enemy.name() << " is stunned!\n";
            }
            return true;
        }
        case AbilityId::Backstab: {
            player.spendMana(a.cost);
            int dmg = enemy.takeDamage(static_cast<int>(player.rollAttack() * 1.6), true);
            cout << player.name() << " backstabs " << enemy.name()
                      << " for " << dmg << " damage (ignores armor)!\n";
            return true;
        }
        case AbilityId::PoisonDart: {
            player.spendMana(a.cost);
            int dmg = enemy.takeDamage(static_cast<int>(player.rollAttack() * 0.7));
            cout << "A poison dart hits " << enemy.name() << " for " << dmg << " damage!\n";
            if (enemy.isAlive()) {
                int tick = max(3, player.attackStat() / 4);
                enemy.poison(tick, 3);
                cout << enemy.name() << " is poisoned (" << tick << " damage per turn, 3 turns).\n";
            }
            return true;
        }
        case AbilityId::ShadowStep: {
            player.spendMana(a.cost);
            player.evade();
            cout << player.name() << " melts into the shadows, ready to dodge.\n";
            return true;
        }
        case AbilityId::Fireball: {
            player.spendMana(a.cost);
            int dmg = enemy.takeDamage(static_cast<int>(player.rollAttack() * 2.4), true);
            cout << player.name() << " hurls a Fireball at " << enemy.name()
                      << " for " << dmg << " damage (ignores armor)!\n";
            return true;
        }
        case AbilityId::FrostBolt: {
            player.spendMana(a.cost);
            int dmg = enemy.takeDamage(static_cast<int>(player.rollAttack() * 1.2), true);
            cout << "A Frost Bolt strikes " << enemy.name() << " for " << dmg << " damage!\n";
            if (enemy.isAlive() && randRange(1, 100) <= 50) {
                enemy.stun();
                cout << enemy.name() << " is frozen solid!\n";
            }
            return true;
        }
        case AbilityId::Mend: {
            if (player.hp() == player.maxHp()) {
                cout << "You're already at full health!\n";
                return false;
            }
            player.spendMana(a.cost);
            int healed = player.heal(30);
            cout << player.name() << " casts Mend and recovers " << healed << " HP.\n";
            return true;
        }
        case AbilityId::Smite: {
            player.spendMana(a.cost);
            int dmg = enemy.takeDamage(static_cast<int>(player.rollAttack() * 1.7), true);
            cout << player.name() << " calls down Smite on " << enemy.name()
                      << " for " << dmg << " radiant damage (ignores armor)!\n";
            return true;
        }
        case AbilityId::HolyLight: {
            if (player.hp() == player.maxHp()) {
                cout << "You're already at full health!\n";
                return false;
            }
            player.spendMana(a.cost);
            int healed = player.heal(25);
            cout << player.name() << " invokes Holy Light and recovers " << healed << " HP.\n";
            return true;
        }
    }
    return false;
}

// ---------- Combat turns ----------

void playerTurn(Player& player, Enemy& enemy) {
    player.startTurn();
    player.regenMana();

    const auto& abilities = player.abilities();
    const int n = static_cast<int>(abilities.size());
    const int defendChoice = n + 2;
    const int potionChoice = n + 3;

    while (true) {
        cout << "\nYour move:\n  1) Attack\n";
        for (int i = 0; i < n; ++i) {
            cout << "  " << (i + 2) << ") " << abilities[i].name
                      << " (" << abilities[i].cost << " " << player.resource() << ") - "
                      << abilities[i].desc << "\n";
        }
        cout << "  " << defendChoice << ") Defend (take half damage next hit)\n"
                  << "  " << potionChoice << ") Use Potion (+35 HP)\n";

        int choice = readChoice(1, potionChoice);

        if (choice == 1) {
            bool crit = false;
            int dmg = enemy.takeDamage(player.basicAttack(crit));
            cout << player.name() << " attacks " << enemy.name()
                      << " for " << dmg << " damage" << (crit ? " (CRITICAL HIT)!" : "!") << "\n";
            return;
        }
        if (choice <= n + 1) {
            if (castAbility(player, enemy, abilities[choice - 2])) return;
            continue;  // couldn't cast; pick again
        }
        if (choice == defendChoice) {
            player.defend();
            cout << player.name() << " braces for impact.\n";
            return;
        }
        // Potion
        if (player.potions() == 0) {
            cout << "You're out of potions!\n";
            continue;
        }
        if (!player.canUsePotion()) {
            cout << "You're already at full health!\n";
            continue;
        }
        int healed = player.usePotion();
        cout << player.name() << " drinks a potion and recovers " << healed << " HP.\n";
        return;
    }
}

void enemyTurn(Enemy& enemy, Player& player) {
    enemy.startTurn();

    int poisonDmg = enemy.tickPoison();
    if (poisonDmg > 0) {
        cout << enemy.name() << " suffers " << poisonDmg << " poison damage.\n";
        if (!enemy.isAlive()) return;
    }

    if (enemy.consumeStun()) {
        cout << enemy.name() << " is stunned and can't act!\n";
        return;
    }

    EnemyAction action = enemy.chooseAction();
    if (action != EnemyAction::Defend && player.tryEvade()) {
        cout << player.name() << " slips away from " << enemy.name() << "'s attack!\n";
        return;
    }

    switch (action) {
        case EnemyAction::Attack: {
            int dmg = player.takeDamage(enemy.rollAttack());
            cout << enemy.name() << " attacks you for " << dmg << " damage!\n";
            break;
        }
        case EnemyAction::HeavyAttack: {
            int dmg = player.takeDamage(enemy.rollHeavyAttack());
            cout << enemy.name() << " lands a HEAVY attack for " << dmg << " damage!\n";
            break;
        }
        case EnemyAction::Defend:
            enemy.defend();
            cout << enemy.name() << " raises its guard.\n";
            break;
    }
}

// Fights one enemy to the death. Returns true if the player won.
bool runBattle(Player& player, Enemy& enemy) {
    int round = 1;
    while (player.isAlive() && enemy.isAlive()) {
        cout << "\n------ Round " << round++ << " ------\n";
        player.printStatus();
        cout << "\n";
        enemy.printStatus();
        cout << "\n";

        playerTurn(player, enemy);
        if (!enemy.isAlive()) break;

        enemyTurn(enemy, player);
    }
    return player.isAlive();
}

// ---------- Village: shop & tavern ----------

void runShop(Player& player, ShopState& shop) {
    cout << "\n==============================\n"
              << "    OAKHAVEN GENERAL STORE\n"
              << "==============================\n"
              << "\"Welcome, traveler! Take a look.\"\n";

    while (true) {
        cout << "\n";
        player.printStats();
        player.printStatus();
        cout << "\n\n"
                  << "  1) Potion (+1)                          " << shop.potionPrice()   << "g\n"
                  << "  2) Full Heal                            " << shop.fullHealPrice() << "g\n"
                  << "  3) Sharpen Weapon (+3 ATK)              " << shop.attackPrice()   << "g\n"
                  << "  4) Reinforce Armor (+2 DEF)             " << shop.defensePrice()  << "g\n"
                  << "  5) Vitality (+20 Max HP)                " << shop.vitalityPrice() << "g\n"
                  << "  6) Focus Crystal (+10 Max " << player.resource() << ")"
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
        "\"Every 5th creature in the Whispering Forest is a towering Boss. Bring potions!\"",
        "\"Trolls roam the Echoing Caves—great for mid-game training and fat pouches of gold.\"",
        "\"Weapon tempering in the shop multiplies all your attack and ability damage!\"",
        "\"Armor won't save foes from Backstab, Fireball, or Smite.\"",
        "\"Five rooms deep in the old dungeon, a boss guards the treasure hoard...\""};

    cout << "\n==============================\n"
              << "    THE RUSTY DRAGON TAVERN\n"
              << "==============================\n"
              << "\"Pull up a chair by the hearth, friend.\"\n";

    while (true) {
        cout << "\n";
        player.printStatus();
        cout << "\n\n"
                  << "  1) Rent a room (Full HP & " << player.resource() << ")     15g\n"
                  << "  2) Listen to local rumors               Free\n"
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

// ---------- Class selection ----------

Player chooseClass(const string& name) {
    vector<ClassDef> classes = allClasses();

    cout << "\nChoose your class:\n";
    for (size_t i = 0; i < classes.size(); ++i) {
        const ClassDef& c = classes[i];
        cout << "\n  " << (i + 1) << ") " << c.name << " - " << c.blurb << "\n"
                  << "     HP " << c.hp << "  ATK " << c.attack << "  DEF " << c.defense
                  << "  " << c.resource << " " << c.mana << "\n"
                  << "     Skills: ";
        for (size_t j = 0; j < c.abilities.size(); ++j) {
            cout << (j ? ", " : "") << c.abilities[j].name;
        }
        cout << "\n";
    }

    int choice = readChoice(1, static_cast<int>(classes.size()));
    return Player(name, classes[choice - 1]);
}