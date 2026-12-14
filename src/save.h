#ifndef SAVE_H
#define SAVE_H

#include "player.h"

int save_player(const Player *p, const GameTime *t, const char *filename);
int load_player(Player **p, GameTime **t, const char *filename);

#endif // SAVE_H
