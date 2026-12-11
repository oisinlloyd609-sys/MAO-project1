// Player.cpp
// Team MAO
#include "Player.h"
#include <iostream>

using namespace std;

// Class bonuses are ADDED to the race's base stats.
// Columns: type, name, blurb, resource, hp, attack, defense, mana, manaRegen, critChance, abilities
vector<ClassDef> allClasses() {
    return {
        {PlayerClass::Barbarian, "Barbarian", "Raging brute with huge health and heavy hits.",
         "Rage", 70, 8, 1, 10, 5, 10,
         {{AbilityId::PowerStrike, "Power Strike", 15, "A mighty blow for double damage"}}},

        {PlayerClass::Bard, "Bard", "Charismatic caster who weaves magic and music.",
         "Insperation", 25, 4, 0, 30, 6, 10,
         {{AbilityId::Fireball, "Fireball", 20, "Massive fire damage, ignores armor"},
          {AbilityId::FrostBolt, "Frost Bolt", 12, "Ice damage, 50% chance to freeze"},
          {AbilityId::Mend, "Mend", 15, "Heal 30 HP"}}},

        {PlayerClass::Cleric, "Cleric", "Armoured priest with divine magic and healing.",
         "Faith", 45, 4, 3, 25, 6, 5,
         {{AbilityId::Fireball, "Fireball", 20, "Massive fire damage, ignores armor"},
          {AbilityId::FrostBolt, "Frost Bolt", 12, "Ice damage, 50% chance to freeze"},
          {AbilityId::Mend, "Mend", 15, "Heal 30 HP"}}},

        {PlayerClass::Druid, "Druid", "Nature caster who draws on the wild.",
         "Spell Slots", 35, 4, 1, 30, 7, 5,
         {{AbilityId::Fireball, "Fireball", 20, "Massive fire damage, ignores armor"},
          {AbilityId::FrostBolt, "Frost Bolt", 12, "Ice damage, 50% chance to freeze"},
          {AbilityId::Mend, "Mend", 15, "Heal 30 HP"}}},

        {PlayerClass::Fighter, "Fighter", "Balanced warrior with strong, reliable damage.",
         "Stamina", 50, 8, 2, 10, 5, 10,
         {{AbilityId::PowerStrike, "Power Strike", 15, "A mighty blow for double damage"}}},

        {PlayerClass::Monk, "Monk", "Disciplined martial artist with sharp, precise strikes.",
         "Ki", 35, 7, 1, 15, 6, 15,
         {{AbilityId::PowerStrike, "Power Strike", 15, "A mighty blow for double damage"}}},

        {PlayerClass::Paladin, "Paladin", "Holy knight blending sturdy armor with radiant magic.",
         "Faith", 65, 5, 4, 15, 6, 8,
         {{AbilityId::Smite, "Smite", 14, "Radiant strike for 1.7x damage, ignores armor"},
          {AbilityId::HolyLight, "Holy Light", 16, "Restore 25 HP with divine warmth"}}},

        {PlayerClass::Ranger, "Ranger", "Skilled hunter with accurate strikes and frequent crits.",
         "Stamina", 40, 7, 1, 15, 5, 20,
         {{AbilityId::PowerStrike, "Power Strike", 15, "A mighty blow for double damage"}}},

        {PlayerClass::Rogue, "Rogue", "Fragile and fast, with crits, poison and evasion.",
         "Shadows", 25, 7, 0, 20, 6, 25,
         {{AbilityId::Backstab, "Backstab", 12, "Strike a weak point, ignores armor"},
          {AbilityId::PoisonDart, "Poison Dart", 10, "Light hit plus poison for 3 turns"},
          {AbilityId::ShadowStep, "Shadow Step", 14, "Vanish and dodge the next attack"}}},

        {PlayerClass::Sorcerer, "Sorcerer", "Innate caster with a deep pool and explosive magic.",
         "Spell Slots", 15, 4, 0, 35, 8, 5,
         {{AbilityId::Fireball, "Fireball", 20, "Massive fire damage, ignores armor"},
          {AbilityId::FrostBolt, "Frost Bolt", 12, "Ice damage, 50% chance to freeze"},
          {AbilityId::Mend, "Mend", 15, "Heal 30 HP"}}},

        {PlayerClass::Warlock, "Warlock", "Pact-bound caster with dark magic and steady endurance.",
         "Spell Slots", 30, 4, 1, 30, 7, 5,
         {{AbilityId::Fireball, "Fireball", 20, "Massive fire damage, ignores armor"},
          {AbilityId::FrostBolt, "Frost Bolt", 12, "Ice damage, 50% chance to freeze"},
          {AbilityId::Mend, "Mend", 15, "Heal 30 HP"}}},

        {PlayerClass::Wizard, "Wizard", "Frail scholar with powerful spells and a deep mana pool.",
         "Spell Slots", 20, 4, 0, 30, 8, 5,
         {{AbilityId::Fireball, "Fireball", 20, "Massive fire damage, ignores armor"},
          {AbilityId::FrostBolt, "Frost Bolt", 12, "Ice damage, 50% chance to freeze"},
          {AbilityId::Mend, "Mend", 15, "Heal 30 HP"}}},

        {PlayerClass::Artificer, "Artificer", "Inventor who mixes tinkered gadgets with magic.",
         "Energy", 40, 4, 2, 30, 6, 5,
         {{AbilityId::Fireball, "Fireball", 20, "Massive fire damage, ignores armor"},
          {AbilityId::FrostBolt, "Frost Bolt", 12, "Ice damage, 50% chance to freeze"},
          {AbilityId::Mend, "Mend", 15, "Heal 30 HP"}}},
    };
}

// Race base stats and the classes each race can choose.
// Columns: type, name, playstyle, hp, attack, defense, mana, classes
vector<RaceDef> allRaces() {
    using C = PlayerClass;
    return {
        {PlayerRace::Human, "Human",
         "Lots of variety, quantity over quality.",
         60, 10, 2, 20,
         {C::Fighter, C::Rogue, C::Wizard, C::Barbarian, C::Bard, C::Cleric,
          C::Monk, C::Paladin, C::Ranger, C::Sorcerer, C::Warlock}},

        {PlayerRace::Elf, "Elf",
         "Lots of effects, weak benefits but cost little to nothing, very powerful, quality over quantity.",
         50, 10, 1, 30,
         {C::Druid, C::Cleric, C::Paladin, C::Sorcerer, C::Bard, C::Fighter,
          C::Ranger, C::Rogue, C::Wizard}},

        {PlayerRace::Dwarf, "Dwarf",
         "Stat heavy, powerful, mix of quality and quantity.",
         75, 10, 4, 15,
         {C::Paladin, C::Cleric, C::Fighter, C::Warlock, C::Barbarian, C::Druid,
          C::Monk, C::Rogue, C::Wizard, C::Artificer}},

        {PlayerRace::Halfling, "Halfling",
         "Lots of effects, wait for benefits, quality under quantity.",
         50, 9, 2, 25,
         {C::Rogue, C::Druid, C::Ranger, C::Fighter, C::Wizard, C::Artificer}},

        {PlayerRace::Dragonborn, "Dragonborn",
         "Some effects, sacrifice for benefits, very powerful, quality over quantity.",
         70, 12, 3, 20,
         {C::Sorcerer, C::Barbarian, C::Bard, C::Paladin, C::Cleric, C::Fighter,
          C::Monk, C::Ranger, C::Warlock, C::Wizard}},

        {PlayerRace::Gnome, "Gnome",
         "Sacrifice for benefits, very powerful, quality over quantity.",
         50, 9, 1, 35,
         {C::Artificer, C::Wizard, C::Druid, C::Fighter, C::Ranger, C::Rogue}},

        {PlayerRace::HalfElf, "Half-Elf",
         "Lots of effects, sacrifice for benefits, very powerful, quality over quantity.",
         58, 10, 2, 25,
         {C::Ranger, C::Druid, C::Fighter, C::Rogue, C::Sorcerer, C::Bard,
          C::Cleric, C::Monk, C::Paladin, C::Wizard}},

        {PlayerRace::HalfOrc, "Half-Orc",
         "Sacrifice for benefits, powerful, quantity heavy.",
         70, 12, 3, 10,
         {C::Barbarian, C::Druid, C::Monk, C::Warlock, C::Ranger, C::Rogue}},

        {PlayerRace::Tiefling, "Tiefling",
         "Lots of effects, sacrifice for benefits, very powerful, quality over quantity.",
         55, 10, 2, 30,
         {C::Bard, C::Paladin, C::Ranger, C::Warlock, C::Barbarian, C::Fighter,
          C::Rogue, C::Sorcerer, C::Wizard}},
    };
}

// ---------- Character creation: race, then class ----------

static const ClassDef& classOf(PlayerClass type, const vector<ClassDef>& all) {
    for (const ClassDef& c : all) {
        if (c.type == type) return c;
    }
    return all.front();   // shouldn't happen: every race lists real classes
}

RaceDef chooseRace() {
    vector<RaceDef> races = allRaces();
    vector<ClassDef> classes = allClasses();

    cout << "\nChoose your race:\n";
    for (size_t i = 0; i < races.size(); ++i) {
        const RaceDef& r = races[i];
        cout << "\n  " << (i + 1) << ") " << r.name
             << "  -  base HP " << r.hp << "  ATK " << r.attack << "  DEF " << r.defense
             << "  Resource " << r.mana << "\n"
             << "     " << r.playstyle << "\n"
             << "     Classes: ";
        for (size_t j = 0; j < r.classes.size(); ++j) {
            cout << (j ? ", " : "") << classOf(r.classes[j], classes).name;
        }
        cout << "\n";
    }

    int choice = readChoice(1, static_cast<int>(races.size()));
    clearScreen();
    return races[choice - 1];
}

Player chooseClass(const string& name, const RaceDef& race) {
    vector<ClassDef> classes = allClasses();

    cout << "\nChoose your class (" << race.name << "):\n";
    for (size_t i = 0; i < race.classes.size(); ++i) {
        const ClassDef& c = classOf(race.classes[i], classes);
        cout << "\n  " << (i + 1) << ") " << c.name << " - " << c.blurb << "\n"
             << "     HP " << race.hp + c.hp << "  ATK " << race.attack + c.attack
             << "  DEF " << race.defense + c.defense
             << "  " << c.resource << " " << race.mana + c.mana << "\n"
             << "     Skills: ";
        for (size_t j = 0; j < c.abilities.size(); ++j) {
            cout << (j ? ", " : "") << c.abilities[j].name;
        }
        cout << "\n";
    }

    int choice = readChoice(1, static_cast<int>(race.classes.size()));
    clearScreen();
    return Player(name, race, classOf(race.classes[choice - 1], classes));
}
