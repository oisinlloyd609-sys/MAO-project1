// Player.h
// Team MAO
#ifndef PLAYER_H
#define PLAYER_H

#include "Character.h"
#include <iomanip>
#include <vector>

enum class PlayerClass { Fighter, Tank, Assassin, Mage, Paladin };

enum class AbilityId {
    PowerStrike, ShieldBash,            // Fighter, Tank
    Backstab, PoisonDart, ShadowStep,   // Assassin spells
    Fireball, FrostBolt, Mend,          // Mage spells
    Smite, HolyLight                    // Paladin spells
};

struct Ability {
    AbilityId id;
    std::string name;
    int cost;
    std::string desc;
};

struct ClassDef {
    PlayerClass type;
    std::string name;
    std::string blurb;
    std::string resource;  // what abilities cost
    int hp, attack, defense;
    int mana, manaRegen;
    int critChance;        // % chance for basic attacks to deal double damage
    std::vector<Ability> abilities;
};

std::vector<ClassDef> allClasses();   // defined in Player.cpp

class Player : public Character {
public:
    Player(std::string name, const ClassDef& def)
        : Character(std::move(name), def.hp, def.attack, def.defense),
          def_(def), mana_(def.mana), maxMana_(def.mana) {}

    const std::string& className() const { return def_.name; }
    const std::string& resource() const { return def_.resource; }
    const std::vector<Ability>& abilities() const { return def_.abilities; }

    int potions() const { return potions_; }
    int mana() const { return mana_; }
    int maxMana() const { return maxMana_; }
    int gold() const { return gold_; }

    // Experience & levelling.
    static constexpr int kStatPointsPerLevel = 3;
    int level() const { return level_; }
    int xp() const { return xp_; }
    int xpToNext() const { return 40 + 20 * level_; }
    int statPoints() const { return statPoints_; }

    // Rebuilds basic progress from a save file. For old saves that lack upgrade
    // data, stat points for the levels already gained are handed back.
    void restore(int level, int xp, int gold, int hp) {
        level_ = std::max(1, level);
        xp_ = std::max(0, xp);
        gold_ = std::max(0, gold);
        statPoints_ = (level_ - 1) * kStatPointsPerLevel;
        setHp(hp);
    }

    // Restores the upgraded stats from a save file (the counterpart of what the
    // shop and stat-point screens change). Call after restore().
    void restoreStats(int maxHp, int attack, int defense, int maxMana,
                      double dmgMult, int statPoints, int potions) {
        maxHp_ = std::max(1, maxHp);
        attack_ = attack;
        defense_ = defense;
        maxMana_ = std::max(0, maxMana);
        mana_ = maxMana_;
        damageMult_ = dmgMult;
        statPoints_ = std::max(0, statPoints);
        potions_ = std::max(0, potions);
        hp_ = std::min(hp_, maxHp_);
    }

    // Adds XP and levels up as many times as needed. Returns levels gained.
    int addXp(int amount) {
        xp_ += amount;
        int gained = 0;
        while (xp_ >= xpToNext()) {
            xp_ -= xpToNext();
            ++level_;
            statPoints_ += kStatPointsPerLevel;
            ++gained;
        }
        return gained;
    }
    bool spendStatPoint() {
        if (statPoints_ <= 0) return false;
        --statPoints_;
        return true;
    }

    // Basic attack with the class's crit chance.
    int basicAttack(bool& crit) const {
        int dmg = rollAttack();
        crit = randRange(1, 100) <= def_.critChance;
        return crit ? dmg * 2 : dmg;
    }

    bool canAfford(int cost) const { return mana_ >= cost; }
    void spendMana(int cost) { mana_ -= cost; }
    void regenMana() { mana_ = std::min(maxMana_, mana_ + def_.manaRegen); }
    void restoreMana() { mana_ = maxMana_; }
    void increaseMaxMana(int amount) { maxMana_ += amount; mana_ += amount; }

    bool canUsePotion() const { return potions_ > 0 && hp_ < maxHp_; }
    int usePotion() {
        --potions_;
        return heal(35);
    }
    void addPotion() { ++potions_; }

    void addGold(int amount) { gold_ += amount; }
    bool spendGold(int amount) {
        if (gold_ < amount) return false;
        gold_ -= amount;
        return true;
    }

    void printStatus() const {
        Character::printStatus();
        std::cout << "  " << def_.resource << " " << mana_ << "/" << maxMana_
                  << "  Potions: " << potions_
                  << "  Gold: " << gold_
                  << "  Lv " << level_ << " (" << xp_ << "/" << xpToNext() << " XP)";
        if (statPoints_ > 0) std::cout << "  [" << statPoints_ << " stat pts]";
    }

    void printStats() const {
        std::cout << def_.name << " Lv " << level_ << " (" << xp_ << "/" << xpToNext() << " XP)"
                  << "  ATK " << attack_
                  << " (" << std::fixed << std::setprecision(2) << damageMult_ << "x DMG)"
                  << "  DEF " << defense_
                  << "  Max HP " << maxHp_ << "  Max " << def_.resource << " " << maxMana_
                  << "  Unspent points: " << statPoints_ << "\n";
    }

private:
    ClassDef def_;
    int mana_;
    int maxMana_;
    int potions_ = 3;
    int gold_ = 0;
    int level_ = 1;
    int xp_ = 0;
    int statPoints_ = 0;
};

// Character creation (defined in Player.cpp)
Player chooseClass(const std::string& name);

#endif
