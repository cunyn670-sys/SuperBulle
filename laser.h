#ifndef SUPER_BULLE_LASER_H
#define SUPER_BULLE_LASER_H

#include "config.h"
#include "player.h"

typedef struct
{
    int state;
    int timer;
    int cooldown;
    int x;
    int previous_x;
} VerticalLaser;

enum
{
    LASER_IDLE,
    LASER_WARNING,
    LASER_ACTIVE
};

void init_vertical_laser(VerticalLaser *laser);
void update_vertical_laser(VerticalLaser *laser, int level_index);
int player_hit_by_vertical_laser(const VerticalLaser *laser, const Player *player);

#endif //SUPER_BULLE_LASER_H
