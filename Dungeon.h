// Dungeon.h
// Team MAO
#ifndef DUNGEON_H
#define DUNGEON_H

#include <string>
#include <vector>
#include <random>

class Player;
struct Progress;

enum class RoomType
{
    ENTRANCE,
    COMBAT,
    EMPTY,
    TRAP,
    REST,
    TREASURE,
    BOSS
};

struct Room
{
    RoomType type;
    std::string name;
    std::string description;
    bool visited = false;
};

class Dungeon
{
public:
    static const int ROOM_COUNT = 5;

    Dungeon();                       // generates a dungeon straight away

    void generate();                 // (re)build the 5 rooms: entrance, 3 middle rooms, boss

    // getters
    int  getCurrentIndex() const { return current; }
    int  getTreasureIndex() const { return treasureIndex; }
    int  getRoomCount() const { return (int)rooms.size(); }
    const Room& getCurrentRoom() const { return rooms[current]; }
    const Room& getRoom(int i) const { return rooms[i]; }
    bool isFinished() const { return finished; }

    // movement
    bool moveForward();              // go to next room, false if at boss room
    bool moveBack();                 // go to previous room, false if at entrance

    // display
    void describeCurrentRoom();      // prints the room you are in
    void showMap() const;            // prints visited rooms; unvisited are "?"

    static std::string typeToString(RoomType t);

private:
    std::vector<Room> rooms;
    int  current;
    int  treasureIndex;
    bool finished;

    std::mt19937 rng;

    int randomInt(int lo, int hi);   // inclusive
    Room makeRoom(RoomType type);
};

// Walks the player through a generated dungeon (defined in Dungeon.cpp).
// Returns false if the player died.
bool exploreDungeon(Player& player, Progress& prog);

#endif
