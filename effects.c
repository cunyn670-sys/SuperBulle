#include "effects.h"

void init_effects(Effect effects[MAX_EFFECTS])
{
    int i;

    for (i = 0; i < MAX_EFFECTS; ++i)
    {
        effects[i].x = 0;
        effects[i].y = 0;
        effects[i].size = EFFECT_IMPACT_SIZE;
        effects[i].frame = 0;
        effects[i].timer = 0;
        effects[i].active = 0;
    }
}

void spawn_effect(Effect effects[MAX_EFFECTS], int center_x, int center_y, int size)
{
    int i;

    for (i = 0; i < MAX_EFFECTS; ++i)
    {
        if (!effects[i].active)
        {
            effects[i].x = center_x - size / 2;
            effects[i].y = center_y - size / 2;
            effects[i].size = size;
            effects[i].frame = 0;
            effects[i].timer = EFFECT_FRAME_DURATION;
            effects[i].active = 1;
            return;
        }
    }
}

void update_effects(Effect effects[MAX_EFFECTS])
{
    int i;

    for (i = 0; i < MAX_EFFECTS; ++i)
    {
        if (!effects[i].active)
        {
            continue;
        }

        effects[i].timer--;
        if (effects[i].timer > 0)
        {
            continue;
        }

        effects[i].timer = EFFECT_FRAME_DURATION;
        effects[i].frame++;
        if (effects[i].frame >= EFFECT_FRAME_COUNT)
        {
            effects[i].active = 0;
        }
    }
}
