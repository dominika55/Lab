#include "save.h"
#include <stdio.h>


static int read_player_body(FILE *f, Player *np, GameTime *t) {
    if (f == NULL || np == NULL || t == NULL) return 0;

    if (fscanf(f, "%32s", np->name) != 1) return 0;
    if (fscanf(f, "%d %d %d %d %d %d %d",
               &np->hp, &np->max_hp, &np->stamina, &np->max_stamina,
               &np->gold, &np->attack, &np->defense) != 7) return 0;

    for (int i = 0; i < INVENTORY_SIZE; ++i) {
        int v;
        if (fscanf(f, "%d", &v) != 1) return 0;
        np->inventory[i] = (ItemType)v;
    }

    if (fscanf(f, "%d %d", &t->day, &t->hour) != 2) return 0;

    if (fscanf(f, "%d %d %d %d %d %d %d %lf %lf",
               &np->stats.total_steps,
               &np->stats.res_gathered,
               &np->stats.heal_collected,
               &np->stats.monsters_defeated,
               &np->stats.max_floor,
               &np->stats.max_damage_dealt,
               &np->stats.max_damage_taken,
               &np->stats.min_floor_time_sec,
               &np->stats.total_play_time_sec) != 9) return 0;

    return 1;
}


int save_player(const Player *p, const GameTime *t, const char *filename) {
    if (p == NULL || t == NULL || filename == NULL) return 0;

    FILE *f = fopen(filename, "w");
    if (f == NULL) {
        printf("Не удалось открыть файл для записи: %s\n", filename);
        return 0;
    }

    fprintf(f, "%s\n", p->name);
    fprintf(f, "%d %d %d %d %d %d %d\n",
            p->hp, p->max_hp, p->stamina, p->max_stamina,
            p->gold, p->attack, p->defense);

    for (int i = 0; i < INVENTORY_SIZE; ++i) {
        fprintf(f, "%d ", p->inventory[i]);
    }
    fprintf(f, "\n");

    fprintf(f, "%d %d\n", t->day, t->hour);

    fprintf(f, "%d %d %d %d %d %d %d %.0f %.0f\n",
            p->stats.total_steps,
            p->stats.res_gathered,
            p->stats.heal_collected,
            p->stats.monsters_defeated,
            p->stats.max_floor,
            p->stats.max_damage_dealt,
            p->stats.max_damage_taken,
            p->stats.min_floor_time_sec,
            p->stats.total_play_time_sec);

    fclose(f);
    printf("Сохранено в %s\n", filename);
    return 1;
}


int load_player(Player **p, GameTime **t, const char *filename) {
    if (p == NULL || t == NULL || *t == NULL || filename == NULL) return 0;

    FILE *f = fopen(filename, "r");
    if (f == NULL) {
        printf("Файл сохранения не найден: %s\n", filename);
        return 0;
    }

    Player *np = player_create("");
    if (np == NULL) { fclose(f); return 0; }

    if (!read_player_body(f, np, *t)) {
        player_destroy(np);
        fclose(f);
        printf("Файл повреждён: %s\n", filename);
        return 0;
    }

    if (*p != NULL) player_destroy(*p);
    *p = np;
    fclose(f);
    printf("Загружено из %s\n", filename);
    return 1;
}
