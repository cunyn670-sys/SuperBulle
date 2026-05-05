#ifndef SUPER_BULLE_EFFECTS_H
#define SUPER_BULLE_EFFECTS_H

#include "config.h"

typedef struct
{
    int x;
    int y;
    int size;
    int frame;
    int timer;
    int active;
} Effect;

void init_effects(Effect effects[MAX_EFFECTS]);
void spawn_effect(Effect effects[MAX_EFFECTS], int center_x, int center_y, int size);
void update_effects(Effect effects[MAX_EFFECTS]);

#endif //SUPER_BULLE_EFFECTS_H
