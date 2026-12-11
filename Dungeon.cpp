// Dungeon.cpp
// Team MAO
#include "Dungeon.h"
#include <iostream>
#include <chrono>

using namespace std;

Dungeon::Dungeon()
    : current(0), treasureIndex(-1), finished(false),
      rng((unsigned)chrono::steady_clock::now().time_since_epoch().count())
{
    generate();
}

int Dungeon::randomInt(int lo, int hi)
{
    uniform_int_distribution<int> dist(lo, hi);
    return dist(rng);
}

Room Dungeon::makeRoom(RoomType type)
{
    Room r;
    r.type = type;

    switch (type)
    {
    case RoomType::ENTRANCE:
        r.name = "Entrance Hall";
        r.description = "A crumbling archway leads into the dungeon. Torches flicker on the walls.";
        break;

    case RoomType::COMBAT:
    {
        const char* names[] = {"Goblin Den", "Bone Chamber", "Guard Post"};
        const char* descs[] = {
            "You hear snarling. Enemies lurk in the shadows!",
            "Skeletal remains rattle as something stirs.",
            "A group of armed guards blocks the way."};
        int i = randomInt(0, 2);
        r.name = names[i];
        r.description = descs[i];
        break;
    }

    case RoomType::EMPTY:
    {
        const char* names[] = {"Dusty Corridor", "Empty Cell", "Silent Hall"};
        const char* descs[] = {
            "Cobwebs hang from the ceiling. Nothing here.",
            "An old prison cell. Only rusted chains remain.",
            "Your footsteps echo in the quiet."};
        int i = randomInt(0, 2);
        r.name = names[i];
        r.description = descs[i];
        break;
    }

    case RoomType::TRAP:
    {
        const char* names[] = {"Spike Pit Room", "Dart Gallery"};
        const char* descs[] = {
            "The floor looks unstable... a trap room!",
            "Tiny holes line the walls. Something clicks underfoot!"};
        int i = randomInt(0, 1);
        r.name = names[i];
        r.description = descs[i];
        break;
    }

    case RoomType::REST:
        r.name = "Quiet Alcove";
        r.description = "A safe little nook with a campfire ring. A good place to rest.";
        break;

    case RoomType::TREASURE:
        r.name = "Treasure Room";
        r.description = "Gold glitters in the torchlight. Chests line the walls!";
        break;

    case RoomType::BOSS:
        r.name = "Boss Chamber";
        r.description = "A huge door slams shut behind you. Something massive awaits...";
        break;
    }

    return r;
}

void Dungeon::generate()
{
    rooms.clear();
    current = 0;
    finished = false;

    // pick which of the middle rooms (1..5) holds the treasure
    treasureIndex = randomInt(1, ROOM_COUNT - 2);

    // room types that can fill the other middle rooms
    const RoomType filler[] = {RoomType::COMBAT, RoomType::COMBAT, RoomType::EMPTY,
                               RoomType::TRAP, RoomType::REST};

    for (int i = 0; i < ROOM_COUNT; i++)
    {
        if (i == 0)
            rooms.push_back(makeRoom(RoomType::ENTRANCE));
        else if (i == ROOM_COUNT - 1)
            rooms.push_back(makeRoom(RoomType::BOSS));
        else if (i == treasureIndex)
            rooms.push_back(makeRoom(RoomType::TREASURE));
        else
            rooms.push_back(makeRoom(filler[randomInt(0, 4)]));
    }

    rooms[0].visited = true;
}

bool Dungeon::moveForward()
{
    if (current >= ROOM_COUNT - 1)
        return false;
    current++;
    rooms[current].visited = true;
    return true;
}

bool Dungeon::moveBack()
{
    if (current <= 0)
        return false;
    current--;
    return true;
}

void Dungeon::describeCurrentRoom()
{
    const Room& r = rooms[current];
    cout << "\n=== Room " << (current + 1) << "/" << ROOM_COUNT << ": " << r.name << " ===" << endl;
    cout << r.description << endl;

    if (r.type == RoomType::BOSS)
        cout << "This is the final room. Defeat the boss to clear the dungeon!" << endl;
}

void Dungeon::showMap() const
{
    cout << "\nDungeon map:\n\n  ";
    for (int i = 0; i < (int)rooms.size(); i++)
    {
        if (i > 0)
            cout << " --- ";

        // visited rooms show their type, unvisited rooms show ???
        string label = rooms[i].visited ? typeToString(rooms[i].type) : "???";

        if (i == current)
            cout << "[" << label << "]";   // brackets mark where you are
        else
            cout << label;
    }
    cout << "\n\n  [ ] = you are here" << endl;
}

string Dungeon::typeToString(RoomType t)
{
    switch (t)
    {
    case RoomType::ENTRANCE: return "Entrance";
    case RoomType::COMBAT:   return "Combat";
    case RoomType::EMPTY:    return "Empty";
    case RoomType::TRAP:     return "Trap";
    case RoomType::REST:     return "Rest";
    case RoomType::TREASURE: return "Treasure";
    case RoomType::BOSS:     return "Boss";
    }
    return "Unknown";
}
