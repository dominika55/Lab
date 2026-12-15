#ifndef SAVE_H
#define SAVE_H

#include "player.h"

#define SAVE_SLOTS     3
#define SAVE_SLOT_FMT  "slot%d.sav"

int save_player(const Player *p, const GameTime *t, const char *filename);
int load_player(Player **p, GameTime **t, const char *filename);

int  save_slot(const Player *p, const GameTime *t, int slot);
int  load_slot(Player **p, GameTime **t, int slot);
void show_slots(void);

#endif // SAVE_H
