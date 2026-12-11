// Combat.cpp
// Team MAO
// Turn-based battle logic: abilities, player/enemy turns and the battle loop.
#include "Combat.h"
#include <algorithm>
#include <iostream>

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

        if (player.isAlive()) {   // let the player read the round, then start fresh
            pause();
            clearScreen();
        }
    }
    return player.isAlive();
}
