#include <stdlib.h>
#include "laser.h"

static int random_laser_cooldown(int level_index)
{
    int range;
    int cooldown;

    range = LASER_MAX_COOLDOWN_FRAMES - LASER_MIN_COOLDOWN_FRAMES + 1;
    cooldown = LASER_MIN_COOLDOWN_FRAMES + rand() % range;
    cooldown -= (level_index / LEVELS_PER_CHAPTER) * 35;
    if (cooldown < 190)
    {
        cooldown = 190;
    }

    return cooldown;
}

static int random_laser_x(const VerticalLaser *laser)
{
    int margin;
    int min_x;
    int max_x;
    int range;
    int candidate;
    int attempts;

    margin = LASER_HIT_RADIUS * 4;
    min_x = margin;
    max_x = PLAYFIELD_WIDTH - margin;
    range = max_x - min_x + 1;
    if (range <= 1)
    {
        return PLAYFIELD_WIDTH / 2;
    }

    candidate = min_x + rand() % range;
    attempts = 0;
    while (laser->previous_x >= 0
           && abs(candidate - laser->previous_x) < LASER_HIT_RADIUS * 12
           && attempts < 12)
    {
        candidate = min_x + rand() % range;
        attempts++;
    }

    return candidate;
}

void init_vertical_laser(VerticalLaser *laser)
{
    laser->state = LASER_IDLE;
    laser->timer = 0;
    laser->cooldown = LASER_MIN_COOLDOWN_FRAMES + rand() % 150;
    laser->x = PLAYFIELD_WIDTH / 2;
    laser->previous_x = -1;
}

void update_vertical_laser(VerticalLaser *laser, int level_index)
{
    if (laser->state == LASER_IDLE)
    {
        laser->cooldown--;
        if (laser->cooldown <= 0)
        {
            laser->state = LASER_WARNING;
            laser->timer = LASER_WARNING_FRAMES;
            laser->x = random_laser_x(laser);
            laser->previous_x = laser->x;
        }
        return;
    }

    laser->timer--;
    if (laser->timer > 0)
    {
        return;
    }

    if (laser->state == LASER_WARNING)
    {
        laser->state = LASER_ACTIVE;
        laser->timer = LASER_ACTIVE_FRAMES;
    }
    else
    {
        laser->state = LASER_IDLE;
        laser->cooldown = random_laser_cooldown(level_index);
    }
}

int player_hit_by_vertical_laser(const VerticalLaser *laser, const Player *player)
{
    int center_x;
    int center_y;
    int top_y;
    int bottom_y;

    if (laser->state != LASER_ACTIVE)
    {
        return 0;
    }

    center_x = player->x + player->width / 2;
    center_y = player->y + player->height / 2;
    top_y = 70;
    bottom_y = SCREEN_HEIGHT - 26;

    if (center_y < top_y || center_y > bottom_y)
    {
        return 0;
    }

    return abs(center_x - laser->x) <= LASER_HIT_RADIUS;
}
