#include <time.h>
#include "save.h"
#include <stdio.h>
#include <string.h>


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

    time_t now = time(NULL);
    struct tm *tm = localtime(&now);
    char time_str[32];
    strftime(time_str, sizeof(time_str), "%Y-%m-%d %H:%M", tm);
    fprintf(f, "%s\n", time_str);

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

    char dummy[64];
    fgets(dummy, sizeof(dummy), f);

    if (*p != NULL) player_destroy(*p);
    *p = np;
    fclose(f);
    printf("Загружено из %s\n", filename);
    return 1;
}

int save_slot(const Player *p, const GameTime *t, int slot) {
    if (slot < 1 || slot > SAVE_SLOTS) return 0;
    char filename[64];
    snprintf(filename, sizeof(filename), SAVE_SLOT_FMT, slot);
    return save_player(p, t, filename);
}

int load_slot(Player **p, GameTime **t, int slot) {
    if (slot < 1 || slot > SAVE_SLOTS) return 0;
    char filename[64];
    snprintf(filename, sizeof(filename), SAVE_SLOT_FMT, slot);
    return load_player(p, t, filename);
}

static int slot_preview(int slot, char *name, int *day, int *gold, char *time_str) {
    if (slot < 1 || slot > SAVE_SLOTS) return 0;

    char filename[64];
    snprintf(filename, sizeof(filename), SAVE_SLOT_FMT, slot);

    FILE *f = fopen(filename, "r");
    if (f == NULL) return 0;

    if (fscanf(f, "%32s", name) != 1) { fclose(f); return 0; }

    int hp, mhp, st, mst, atk, def;
    if (fscanf(f, "%d %d %d %d %d %d %d",
               &hp, &mhp, &st, &mst, gold, &atk, &def) != 7) {
        fclose(f);
        return 0;
    }

    for (int i = 0; i < INVENTORY_SIZE; ++i) {
        int v;
        if (fscanf(f, "%d", &v) != 1) { fclose(f); return 0; }
    }

    int hour_dummy;
    if (fscanf(f, "%d %d", day, &hour_dummy) != 2) { fclose(f); return 0; }

    int s1, s2, s3, s4, s5, s6, s7;
    double d1, d2;
    if (fscanf(f, "%d %d %d %d %d %d %d %lf %lf",
               &s1, &s2, &s3, &s4, &s5, &s6, &s7, &d1, &d2) != 9) {
        fclose(f);
        return 0;
    }

    if (fscanf(f, " %31[^\n]", time_str) != 1) { fclose(f); return 0; }
    
    fclose(f);
    return 1;
}

void show_slots(void) {
    char names[SAVE_SLOTS][STR_NAME_LEN];
    int  days[SAVE_SLOTS];
    int  golds[SAVE_SLOTS];
    char times[SAVE_SLOTS][32];
    int  ok[SAVE_SLOTS];

    int max_name = 0;
    int max_day_w = 0;    
    int max_gold_w = 0;

    for (int s = 0; s < SAVE_SLOTS; ++s) {
        names[s][0] = '\0';
        days[s] = golds[s] = 0;
        times[s][0] = '\0';

        ok[s] = slot_preview(s + 1, names[s], &days[s], &golds[s], times[s]);
        if (ok[s]) {
            int name_len = (int)strlen(names[s]);
            if (name_len > max_name) max_name = name_len;

            int day_w = snprintf(NULL, 0, "%d", days[s]);
            if (day_w > max_day_w) max_day_w = day_w;

            int gold_w = snprintf(NULL, 0, "%d", golds[s]);
            if (gold_w > max_gold_w) max_gold_w = gold_w;
        }
    }

    for (int s = 0; s < SAVE_SLOTS; ++s) {
        if (ok[s]) {
            printf("[Слот %d]: %-*s | День %*d | Золото: %*d | Сохранено: %s\n",
                   s + 1,
                   max_name, names[s],
                   max_day_w, days[s],
                   max_gold_w, golds[s],
                   times[s]);
        } else {
            printf("[Слот %d]: ПУСТО\n", s + 1);
        }
    }
}
