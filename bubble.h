#ifndef SUPER_BULLE_BUBBLE_H
#define SUPER_BULLE_BUBBLE_H

#include "config.h"
#include "level.h"

typedef struct
{
    int x;
    int y;
    int width;
    int height;
    int dx;
    int dy;
    int split_count;
    int floor_bounce_count;
    int active;
} Bubble;

void init_bubbles(Bubble bubbles[MAX_BUBBLES], const LevelConfig *config);
int spawn_wave_bubble(Bubble bubbles[MAX_BUBBLES], const LevelConfig *config, int wave_index);
void update_bubbles(Bubble bubbles[MAX_BUBBLES], const LevelConfig *config);
void split_bubble(Bubble bubbles[MAX_BUBBLES], int bubble_index, const LevelConfig *config);
int count_active_bubbles(const Bubble bubbles[MAX_BUBBLES]);

#endif //SUPER_BULLE_BUBBLE_H
