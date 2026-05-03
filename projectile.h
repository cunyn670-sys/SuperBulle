#ifndef SUPER_BULLE_PROJECTILE_H
#define SUPER_BULLE_PROJECTILE_H

#include "config.h"

typedef struct
{
    int x;
    int y;
    int width;
    int height;
    int powered;
    int active;
} Projectile;

void init_projectiles(Projectile projectiles[MAX_PROJECTILES]);
void fire_projectile(Projectile projectiles[MAX_PROJECTILES], int ship_x, int ship_width, int ship_y, int powered);
void update_projectiles(Projectile projectiles[MAX_PROJECTILES]);

#endif //SUPER_BULLE_PROJECTILE_H
