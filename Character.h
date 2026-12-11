// Character.h
// Team MAO
#ifndef CHARACTER_H
#define CHARACTER_H

#include <algorithm>
#include <iostream>
#include <string>
#include <utility>

// Helpers (defined in Character.cpp)
int randRange(int lo, int hi);
int readChoice(int lo, int hi);
void clearScreen();   // wipes the console
void pause();         // waits for Enter (so messages can be read before a clear)

class Character {
public:
    Character(std::string name, int hp, int attack, int defense)
        : name_(std::move(name)), hp_(hp), maxHp_(hp),
          attack_(attack), defense_(defense) {}
    virtual ~Character() = default;

    const std::string& name() const { return name_; }
    int hp() const { return hp_; }
    int maxHp() const { return maxHp_; }
    int attackStat() const { return attack_; }
    int defenseStat() const { return defense_; }
    double damageMult() const { return damageMult_; }
    bool isAlive() const { return hp_ > 0; }

    // Called at the start of this character's own turn.
    void startTurn() { defending_ = false; evading_ = false; }
    void defend() { defending_ = true; }

    // Rolls damage for a normal hit (attack +/- 20%) scaled by weapon multiplier.
    int rollAttack() const {
        int variance = std::max(1, attack_ / 5);
        int base = attack_ + randRange(-variance, variance);
        return std::max(1, static_cast<int>(base * damageMult_));
    }

    // Applies defense (unless pierce) and guard stance; returns damage taken.
    int takeDamage(int raw, bool pierce = false) {
        int dmg = pierce ? std::max(1, raw) : std::max(1, raw - defense_);
        if (defending_) dmg = std::max(1, dmg / 2);
        hp_ = std::max(0, hp_ - dmg);
        return dmg;
    }

    int heal(int amount) {
        int before = hp_;
        hp_ = std::min(maxHp_, hp_ + amount);
        return hp_ - before;
    }

    // Used when loading a save (keeps HP between 1 and max).
    void setHp(int h) { hp_ = std::max(1, std::min(maxHp_, h)); }

    // Status effects.
    void stun() { stunned_ = true; }
    bool consumeStun() {
        if (!stunned_) return false;
        stunned_ = false;
        return true;
    }
    void poison(int dmgPerTurn, int turns) {
        poisonDmg_ = std::max(dmgPerTurn, poisonTurns_ > 0 ? poisonDmg_ : 0);
        poisonTurns_ = turns;
    }
    // Deals poison damage for this turn; returns the amount (0 if not poisoned).
    int tickPoison() {
        if (poisonTurns_ <= 0) return 0;
        --poisonTurns_;
        hp_ = std::max(0, hp_ - poisonDmg_);
        return poisonDmg_;
    }
    void evade() { evading_ = true; }
    bool tryEvade() {
        if (!evading_) return false;
        evading_ = false;
        return true;
    }

    // Permanent upgrades (used by the shop).
    void increaseAttack(int amount) { attack_ += amount; }
    void increaseDefense(int amount) { defense_ += amount; }
    void increaseMaxHp(int amount) { maxHp_ += amount; hp_ += amount; }
    void setDamageMult(double mult) { damageMult_ = mult; }

    void printStatus() const {
        const int barWidth = 20;
        int filled = (hp_ * barWidth) / maxHp_;
        std::cout << name_ << " [" << std::string(filled, '#')
                  << std::string(barWidth - filled, '-') << "] "
                  << hp_ << "/" << maxHp_ << " HP";
        if (poisonTurns_ > 0) std::cout << " (poisoned)";
        if (stunned_) std::cout << " (stunned)";
    }

protected:
    std::string name_;
    int hp_, maxHp_;
    int attack_, defense_;
    double damageMult_ = 1.0;
    bool defending_ = false;
    bool evading_ = false;
    bool stunned_ = false;
    int poisonTurns_ = 0;
    int poisonDmg_ = 0;
};

#endif
