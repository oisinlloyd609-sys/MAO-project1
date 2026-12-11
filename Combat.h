// Combat.h
// Team MAO
// Turn-based battle logic.
#ifndef COMBAT_H
#define COMBAT_H

#include "Player.h"
#include "enemy.h"

bool castAbility(Player& player, Enemy& enemy, const Ability& a);
void playerTurn(Player& player, Enemy& enemy);
void enemyTurn(Enemy& enemy, Player& player);
bool runBattle(Player& player, Enemy& enemy);   // true if the player won

#endif
