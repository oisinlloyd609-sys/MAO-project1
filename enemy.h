// enemy.h
// Team MAO
#ifndef ENEMY_H
#define ENEMY_H

#include "Character.h"

enum class EnemyAction { Attack, HeavyAttack, Defend };

class Enemy : public Character {
public:
    Enemy(std::string name, int hp, int attack, int defense, int goldDrop, int xpDrop)
        : Character(std::move(name), hp, attack, defense),
          goldDrop_(goldDrop), xpDrop_(xpDrop) {}

    // Forest enemy whose stats scale with the level. Every 5th is a boss.
    static Enemy generate(int level);
    // Mid-game cave troll. Every 5th is a chieftain boss.
    static Enemy generateCaveTroll(int caveWave);

    int goldDrop() const { return goldDrop_; }
    int xpDrop() const { return xpDrop_; }

    // Simple AI: mostly attacks, sometimes heavy attack, sometimes guards.
    EnemyAction chooseAction() const;
    int rollHeavyAttack() const { return static_cast<int>(rollAttack() * 1.6); }

private:
    int goldDrop_;
    int xpDrop_;
};

#endif
