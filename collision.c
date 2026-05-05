#include "collision.h"
#include "config.h"
#include "player.h"
#include "projectile.h"
#include "bubble.h"
#include "effects.h"

int rectangles_overlap(int x1, int y1, int w1, int h1, int x2, int y2, int w2, int h2)
{
    /* Test simple de collision entre deux rectangles. */
    return x1 < x2 + w2 && x1 + w1 > x2 && y1 < y2 + h2 && y1 + h1 > y2;
}

int handle_projectile_bubble_collisions(Projectile projectiles[MAX_PROJECTILES], Bubble bubbles[MAX_BUBBLES],
                                        const LevelConfig *config, Effect effects[MAX_EFFECTS])
{
    int i;
    int j;
    int score_gained;

    /* Seules les collisions projectile/bulle rapportent des points. */
    score_gained = 0;

    for (i = 0; i < MAX_PROJECTILES; ++i)
    {
        if (!projectiles[i].active)
        {
            continue;
        }

        for (j = 0; j < MAX_BUBBLES; ++j)
        {
            if (!bubbles[j].active)
            {
                continue;
            }

            if (rectangles_overlap(projectiles[i].x, projectiles[i].y,
                                   projectiles[i].width, projectiles[i].height,
                                   bubbles[j].x, bubbles[j].y, bubbles[j].width, bubbles[j].height))
            {
                projectiles[i].active = 0;
                spawn_effect(effects,
                             bubbles[j].x + bubbles[j].width / 2,
                             bubbles[j].y + bubbles[j].height / 2,
                             bubbles[j].width + 34);
                split_bubble(bubbles, j, config);
                score_gained += 10;
                break;
            }
        }
    }

    return score_gained;
}

int player_hit_by_bubble(const Player *player, const Bubble bubbles[MAX_BUBBLES])
{
    int i;
    int hitbox_x;
    int hitbox_y;
    int hitbox_width;
    int hitbox_height;

    /* La partie est perdue des qu'une bulle touche le vaisseau. */
    hitbox_x = player->x + player->width / 5;
    hitbox_y = player->y + player->height / 5;
    hitbox_width = player->width - (player->width * 2) / 5;
    hitbox_height = player->height - (player->height * 2) / 5;

    for (i = 0; i < MAX_BUBBLES; ++i)
    {
        if (!bubbles[i].active)
        {
            continue;
        }

        if (rectangles_overlap(hitbox_x, hitbox_y, hitbox_width, hitbox_height,
                               bubbles[i].x, bubbles[i].y, bubbles[i].width, bubbles[i].height))
        {
            return 1;
        }
    }

    return 0;
}
