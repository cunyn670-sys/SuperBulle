#include <stdlib.h>
#include "powerup.h"

static int random_respawn_delay(void)
{
    return POWERUP_MIN_RESPAWN_FRAMES
           + rand() % (POWERUP_MAX_RESPAWN_FRAMES - POWERUP_MIN_RESPAWN_FRAMES + 1);
}

static int random_heart_initial_delay(void)
{
    return HEART_FIRST_MIN_SPAWN_FRAMES
           + rand() % (HEART_FIRST_MAX_SPAWN_FRAMES - HEART_FIRST_MIN_SPAWN_FRAMES + 1);
}

static int random_heart_respawn_delay(void)
{
    return HEART_MIN_RESPAWN_FRAMES
           + rand() % (HEART_MAX_RESPAWN_FRAMES - HEART_MIN_RESPAWN_FRAMES + 1);
}

static int rectangles_overlap_local(int x1, int y1, int w1, int h1, int x2, int y2, int w2, int h2)
{
    return x1 < x2 + w2 && x1 + w1 > x2 && y1 < y2 + h2 && y1 + h1 > y2;
}

static void spawn_powerup(PowerUp *powerup)
{
    powerup->width = POWERUP_WIDTH;
    powerup->height = POWERUP_HEIGHT;
    powerup->x = 40 + rand() % (PLAYFIELD_WIDTH - POWERUP_WIDTH - 80);
    powerup->y = SCREEN_HEIGHT - POWERUP_HEIGHT - POWERUP_GROUND_MARGIN;
    powerup->type = POWERUP_WIDE_SHOT;
    powerup->active = 1;
}

static void spawn_heart_pickup(HeartPickup *heart)
{
    heart->width = HEART_WIDTH;
    heart->height = HEART_HEIGHT;
    heart->x = 40 + rand() % (PLAYFIELD_WIDTH - HEART_WIDTH - 80);
    heart->y = SCREEN_HEIGHT - HEART_HEIGHT - POWERUP_GROUND_MARGIN - 28;
    heart->active = 1;
    heart->visible_timer = HEART_VISIBLE_FRAMES;
}

void init_powerup(PowerUp *powerup)
{
    powerup->x = 0;
    powerup->y = SCREEN_HEIGHT - POWERUP_HEIGHT - POWERUP_GROUND_MARGIN;
    powerup->width = POWERUP_WIDTH;
    powerup->height = POWERUP_HEIGHT;
    powerup->active = 0;
    powerup->respawn_timer = POWERUP_FIRST_SPAWN_FRAMES;
    powerup->type = POWERUP_WIDE_SHOT;
}

void update_powerup(PowerUp *powerup)
{
    if (powerup->active)
    {
        return;
    }

    if (powerup->respawn_timer > 0)
    {
        powerup->respawn_timer--;
    }

    if (powerup->respawn_timer <= 0)
    {
        spawn_powerup(powerup);
    }
}

PowerUpType collect_powerup(PowerUp *powerup, const Player *player)
{
    PowerUpType collected_type;

    if (!powerup->active)
    {
        return POWERUP_NONE;
    }

    if (!rectangles_overlap_local(player->x, player->y, player->width, player->height,
                                  powerup->x, powerup->y, powerup->width, powerup->height))
    {
        return POWERUP_NONE;
    }

    collected_type = powerup->type;
    powerup->active = 0;
    powerup->respawn_timer = random_respawn_delay();
    return collected_type;
}

const char *get_powerup_label(PowerUpType type)
{
    if (type == POWERUP_WIDE_SHOT)
    {
        return "Tir large";
    }

    return "Aucun";
}

void init_heart_pickup(HeartPickup *heart)
{
    heart->x = 0;
    heart->y = SCREEN_HEIGHT - HEART_HEIGHT - POWERUP_GROUND_MARGIN - 28;
    heart->width = HEART_WIDTH;
    heart->height = HEART_HEIGHT;
    heart->active = 0;
    heart->respawn_timer = random_heart_initial_delay();
    heart->visible_timer = 0;
}

void update_heart_pickup(HeartPickup *heart)
{
    if (heart->active)
    {
        heart->visible_timer--;
        if (heart->visible_timer <= 0)
        {
            heart->active = 0;
            heart->respawn_timer = random_heart_respawn_delay();
        }
        return;
    }

    if (heart->respawn_timer > 0)
    {
        heart->respawn_timer--;
    }

    if (heart->respawn_timer <= 0)
    {
        spawn_heart_pickup(heart);
    }
}

int collect_heart_pickup(HeartPickup *heart, const Player *player)
{
    if (!heart->active)
    {
        return 0;
    }

    if (!rectangles_overlap_local(player->x, player->y, player->width, player->height,
                                  heart->x, heart->y, heart->width, heart->height))
    {
        return 0;
    }

    heart->active = 0;
    heart->respawn_timer = random_heart_respawn_delay();
    heart->visible_timer = 0;
    return 1;
}
