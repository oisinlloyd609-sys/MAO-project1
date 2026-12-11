// game.cpp
// Team MAO
// Legend of Oakhaven - main entry point

#include <fstream>
#include <iostream>
#include <limits>
#include <optional>
#include <string>
#include "Areas.h"
#include "Dungeon.h"
#include "Village.h"

using namespace std;

// Writes the player's progress to save.txt.
// Lines: name, class, level, hp, xp, gold, location, then (v2 data)
//   maxHp attack defense maxMana damageMult statPoints potions
//   attackBought defenseBought vitalityBought manaBought weaponTier
//   wave caveWave defeated totalGold totalXp
//   race (last line; older saves don't have it)
static void saveGame(const Player& p, const ShopState& shop, const Progress& prog) {
    ofstream out("save.txt");
    if (!out) {
        cout << "Error: Could not save game!\n";
        return;
    }
    out << p.name() << '\n'
        << p.className() << '\n'
        << p.level() << '\n'
        << p.hp() << '\n'
        << p.xp() << '\n'
        << p.gold() << '\n'
        << "Greyfen" << '\n'
        << p.maxHp() << ' ' << p.attackStat() << ' ' << p.defenseStat() << ' '
        << p.maxMana() << ' ' << p.damageMult() << ' ' << p.statPoints() << ' '
        << p.potions() << '\n'
        << shop.attackBought << ' ' << shop.defenseBought << ' ' << shop.vitalityBought << ' '
        << shop.manaBought << ' ' << shop.weaponTier << '\n'
        << prog.wave << ' ' << prog.caveWave << ' ' << prog.defeated << ' '
        << prog.totalGold << ' ' << prog.totalXp << '\n'
        << p.raceName() << '\n';
    out.flush();
    if (!out) {
        cout << "Error: Could not save game!\n";
        return;
    }
    cout << "Game saved successfully!\n";
}

// Reads save.txt and rebuilds a Player (plus shop and progress) from it.
static optional<Player> loadGame(ShopState& shop, Progress& prog) {
    ifstream in("save.txt");
    if (!in) {
        cout << "No save file found!\n";
        return nullopt;
    }

    string name, className, location;
    int level, hp, xp, gold;
    getline(in, name);
    getline(in, className);
    in >> level >> hp >> xp >> gold;
    in.ignore(numeric_limits<streamsize>::max(), '\n');
    getline(in, location);

    if (in.fail()) {
        cout << "Error: Save file is corrupted!\n";
        return nullopt;
    }

    // Upgrade data (missing in old saves).
    int maxHp, atk, def, maxMana, statPts, potions;
    double dmgMult;
    ShopState s;
    Progress pr;
    in >> maxHp >> atk >> def >> maxMana >> dmgMult >> statPts >> potions
       >> s.attackBought >> s.defenseBought >> s.vitalityBought >> s.manaBought >> s.weaponTier
       >> pr.wave >> pr.caveWave >> pr.defeated >> pr.totalGold >> pr.totalXp;
    bool hasUpgrades = !in.fail();

    // Race is stored on the last line. Older saves don't have it, so assume Human.
    string raceName;
    if (hasUpgrades) {
        in >> ws;
        getline(in, raceName);
    }
    RaceDef race = allRaces().front();
    bool raceFound = false;
    for (const RaceDef& r : allRaces()) {
        if (r.name == raceName) {
            race = r;
            raceFound = true;
        }
    }

    for (const ClassDef& d : allClasses()) {
        if (d.name == className) {
            Player p(name, race, d);
            p.restore(level, xp, gold, hp);
            if (hasUpgrades) {
                p.restoreStats(maxHp, atk, def, maxMana, dmgMult, statPts, potions);
                p.setHp(hp);   // clamp against the restored max HP
                shop = s;
                prog = pr;
            } else {
                cout << "(Old save format: upgrades were not stored, stat points refunded.)\n";
            }
            if (!raceFound) cout << "(No race stored in this save; assuming Human.)\n";
            cout << "Game loaded successfully!\n";
            return p;
        }
    }
    cout << "Save file has an unknown class.\n";
    return nullopt;
}

static Player newGame() {
    cout << "Enter your hero's name: ";
    string name;
    getline(cin, name);
    if (name.empty()) name = "Galond";
    RaceDef race = chooseRace();
    return chooseClass(name, race);
}

int main() {
    cout << "=== Through the Veil of Forgotten Stones ===\n"
              << "  1) New Game\n"
              << "  2) Load Game\n";
    int start = readChoice(1, 2);
    clearScreen();

    ShopState shop;
    Progress prog;

    optional<Player> loaded;
    if (start == 2) {
        loaded = loadGame(shop, prog);
        if (!loaded) cout << "Starting a new game instead.\n";
        pause();
        clearScreen();
    }
    Player player = loaded ? *loaded : newGame();

    cout << player.name() << " the " << player.className()
              << " arrives in the village of Greyfen.\n";
    cout << "\n";
    cout << "The Adventures Guild has heard rumours of many monsters lurking in the Fangwood forrest in the Emberwilds. The Guild has tasked you with their culling as part of your Guild initiation.";
    pause();

    bool quit = false;
    while (!quit && player.isAlive()) {
        clearScreen();
        cout << "\n==============================\n"
                  << "     VILLAGE OF Greyfen\n"
                  << "==============================\n";
        player.printStatus();
        cout << "\n\n"
                  << "  1) Visit the general store\n"
                  << "  2) Visit the Rusty Dragon tavern\n"
                  << "  3) Venture into the Fangwood Forest\n"
                  << "  4) Explore the Echoing Caves\n"
                  << "  5) Enter the Old Dungeon\n"
                  << "  6) Spend stat points" << (player.statPoints() > 0
                        ? " (" + to_string(player.statPoints()) + " available)" : "") << "\n"
                  << "  7) Check your character\n"
                  << "  8) Save game\n"
                  << "  9) Leave the game\n";

        switch (readChoice(1, 9)) {
            case 1:
                runShop(player, shop);
                break;
            case 2:
                runTavern(player);
                break;
            case 3:
                if (!exploreForest(player, prog)) {
                    cout << "\n==============================\n"
                              << "Defeat... " << player.name() << " the " << player.className()
                              << " has fallen in the forest.\n";
                }
                pause();
                break;
            case 4:
                if (!exploreCaves(player, prog)) {
                    cout << "\n==============================\n"
                              << "Defeat... " << player.name() << " the " << player.className()
                              << " was crushed by a troll in the caves.\n";
                }
                pause();
                break;
            case 5:
                if (!exploreDungeon(player, prog)) {
                    cout << "\n==============================\n"
                              << "Defeat... " << player.name() << " the " << player.className()
                              << " perished in the dungeon.\n";
                }
                pause();
                break;
            case 6:
                spendStatPoints(player);
                pause();
                break;
            case 7:
                cout << "\n";
                player.printStats();
                pause();
                break;
            case 8:
                saveGame(player, shop, prog);
                pause();
                break;
            case 9:
                quit = true;
                cout << "\nYou leave Greyfen behind. Farewell!\n";
                break;
        }
    }

    cout << "==============================\n"
              << "Class: " << player.className() << "  Level: " << player.level() << "\n"
              << "Enemies defeated: " << prog.defeated << "\n"
              << "Total gold earned: " << prog.totalGold << "\n"
              << "Total XP earned: " << prog.totalXp << "\n"
              << "==============================\n";
    return 0;
}