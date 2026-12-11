// Areas.h
// Team MAO
// Forest / Caves / Dungeon exploration and the progress they track.
#ifndef AREAS_H
#define AREAS_H

#include "Player.h"

struct Progress {
    int wave = 1;       // next forest enemy's level
    int caveWave = 1;   // next cave troll's level
    int defeated = 0;
    int totalGold = 0;
    int totalXp = 0;
};

// All return false if the player died.
bool exploreForest(Player& player, Progress& prog);
bool exploreCaves(Player& player, Progress& prog);
bool exploreDungeon(Player& player, Progress& prog);

#endif
