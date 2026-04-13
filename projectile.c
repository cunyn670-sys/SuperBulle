#include "projectile.h"
#include "config.h"

void init_projectiles(Projectile projectiles[MAX_PROJECTILES])
{
    int i;

    for (i = 0; i < MAX_PROJECTILES; ++i)
    {
        projectiles[i].active = 0;
        projectiles[i].x = 0;
        projectiles[i].y = 0;
    }
}

void fire_projectile(Projectile projectiles[MAX_PROJECTILES], int ship_x, int ship_width, int ship_y)
{
    int i;

    for (i = 0; i < MAX_PROJECTILES; ++i)
    {
        if (!projectiles[i].active)
        {
            projectiles[i].active = 1;
            projectiles[i].x = ship_x + ship_width / 2 - PROJECTILE_WIDTH / 2;
            projectiles[i].y = ship_y - PROJECTILE_HEIGHT;
            return;
        }
    }
}

void update_projectiles(Projectile projectiles[MAX_PROJECTILES])
{
    int i;

    for (i = 0; i < MAX_PROJECTILES; ++i)
    {
        if (projectiles[i].active)
        {
            projectiles[i].y -= PROJECTILE_SPEED;
            if (projectiles[i].y + PROJECTILE_HEIGHT < 0)
            {
                projectiles[i].active = 0;
            }
        }
    }
}
