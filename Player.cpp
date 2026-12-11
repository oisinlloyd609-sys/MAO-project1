// Player.cpp
// Team MAO
#include "Player.h"
#include <iostream>

using namespace std;

vector<ClassDef> allClasses() {
    return {
        {PlayerClass::Fighter, "Fighter", "Balanced warrior with strong, reliable damage.",
         "Stamina", 110, 18, 4, 30, 5, 10,
         {{AbilityId::PowerStrike, "Power Strike", 15, "A mighty blow for double damage"}}},

        {PlayerClass::Tank, "Tank", "Heavily armored and hard to kill, but hits softly.",
         "Stamina", 140, 13, 8, 30, 5, 5,
         {{AbilityId::ShieldBash, "Shield Bash", 12, "Slam your shield; 60% chance to stun"}}},

        {PlayerClass::Assassin, "Assassin", "Fragile and fast, with crits, poison and evasion.",
         "Energy", 85, 17, 2, 40, 6, 25,
         {{AbilityId::Backstab, "Backstab", 12, "Strike a weak point, ignores armor"},
          {AbilityId::PoisonDart, "Poison Dart", 10, "Light hit plus poison for 3 turns"},
          {AbilityId::ShadowStep, "Shadow Step", 14, "Vanish and dodge the next attack"}}},

        {PlayerClass::Mage, "Mage", "Frail spellcaster with powerful magic and a deep mana pool.",
         "Mana", 80, 14, 2, 50, 8, 5,
         {{AbilityId::Fireball, "Fireball", 20, "Massive fire damage, ignores armor"},
          {AbilityId::FrostBolt, "Frost Bolt", 12, "Ice damage, 50% chance to freeze"},
          {AbilityId::Mend, "Mend", 15, "Heal 30 HP"}}},

        {PlayerClass::Paladin, "Paladin", "Holy knight blending sturdy armor with radiant magic.",
         "Faith", 125, 15, 6, 35, 6, 8,
         {{AbilityId::Smite, "Smite", 14, "Radiant strike for 1.7x damage, ignores armor"},
          {AbilityId::HolyLight, "Holy Light", 16, "Restore 25 HP with divine warmth"}}},
    };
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
    clearScreen();
    return Player(name, classes[choice - 1]);
}
