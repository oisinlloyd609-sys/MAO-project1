// enemy.cpp
// Team MAO
#include "enemy.h"
#include <vector>

using namespace std;

Enemy Enemy::generate(int level) {
    static const vector<string> names = {
        "Forest Goblin", "Dire Wolf", "Giant Spider", "Bandit Poacher",
        "Angry Treant", "Orc Brute", "Forest Wraith", "Dark Elf Ranger"};

    bool boss = (level % 5 == 0);
    double mult = boss ? 1.3 : 1.0;

    string name = names[randRange(0, static_cast<int>(names.size()) - 1)];
    if (boss) name = "BOSS " + name;

    int hp      = static_cast<int>((40 + 8 * level) * mult);
    int attack  = static_cast<int>((6 + level) * mult);
    int defense = static_cast<int>((level / 3) * mult);
    int gold    = static_cast<int>((randRange(10, 20) + 5 * level) * (boss ? 2.0 : 1.0));
    int xp      = static_cast<int>((15 + 8 * level) * (boss ? 2.0 : 1.0));

    return Enemy(name, hp, attack, defense, gold, xp);
}

Enemy Enemy::generateCaveTroll(int caveWave) {
    static const vector<string> trollNames = {
        "Cave Troll", "Mossback Troll", "Stoneclub Troll", "Deep Troll", "Barrow Troll"};

    bool boss = (caveWave % 5 == 0);
    double mult = boss ? 1.25 : 1.0;

    string name = trollNames[randRange(0, static_cast<int>(trollNames.size()) - 1)];
    if (boss) name = "BOSS \"Zug Zug\"";

    // Mid-game tuning: slightly tougher than the forest, but ramps up slowly.
    int hp      = static_cast<int>((70 + 8 * caveWave) * mult);
    int attack  = static_cast<int>((10 + caveWave) * mult);
    int defense = static_cast<int>((2 + caveWave / 4) * mult);
    int gold    = static_cast<int>((randRange(22, 35) + 6 * caveWave) * (boss ? 1.8 : 1.0));
    int xp      = static_cast<int>((30 + 9 * caveWave) * (boss ? 1.8 : 1.0));

    return Enemy(name, hp, attack, defense, gold, xp);
}

EnemyAction Enemy::chooseAction() const {
    int roll = randRange(1, 100);
    if (roll <= 60) return EnemyAction::Attack;
    if (roll <= 85) return EnemyAction::HeavyAttack;
    return EnemyAction::Defend;
}
