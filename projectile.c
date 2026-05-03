#include "projectile.h"
#include "config.h"

void init_projectiles(Projectile projectiles[MAX_PROJECTILES])
{
    int i;

    /* Toutes les cases du tableau sont marquees comme libres au depart. */
    for (i = 0; i < MAX_PROJECTILES; ++i)
    {
        projectiles[i].active = 0;
        projectiles[i].x = 0;
        projectiles[i].y = 0;
        projectiles[i].width = PROJECTILE_WIDTH;
        projectiles[i].height = PROJECTILE_HEIGHT;
        projectiles[i].powered = 0;
    }
}

void fire_projectile(Projectile projectiles[MAX_PROJECTILES], int ship_x, int ship_width, int ship_y, int powered)
{
    int i;
    int projectile_width;
    int projectile_height;

    projectile_width = powered ? POWER_PROJECTILE_WIDTH : PROJECTILE_WIDTH;
    projectile_height = powered ? POWER_PROJECTILE_HEIGHT : PROJECTILE_HEIGHT;

    /* On reutilise le premier projectile inactif disponible. */
    for (i = 0; i < MAX_PROJECTILES; ++i)
    {
        if (!projectiles[i].active)
        {
            projectiles[i].active = 1;
            projectiles[i].x = ship_x + ship_width / 2 - projectile_width / 2;
            projectiles[i].y = ship_y - projectile_height;
            projectiles[i].width = projectile_width;
            projectiles[i].height = projectile_height;
            projectiles[i].powered = powered;
            return;
        }
    }
}

void update_projectiles(Projectile projectiles[MAX_PROJECTILES])
{
    int i;

    /* Les tirs montent jusqu'a sortir de l'ecran. */
    for (i = 0; i < MAX_PROJECTILES; ++i)
    {
        if (projectiles[i].active)
        {
            projectiles[i].y -= PROJECTILE_SPEED;
            if (projectiles[i].y + projectiles[i].height < 0)
            {
                projectiles[i].active = 0;
            }
        }
    }
}
