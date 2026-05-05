#ifndef SUPER_BULLE_POWERUP_H
#define SUPER_BULLE_POWERUP_H

#include "config.h"
#include "player.h"

typedef enum
{
    POWERUP_NONE = 0,
    POWERUP_WIDE_SHOT
} PowerUpType;

typedef struct
{
    int x;
    int y;
    int width;
    int height;
    int active;
    int respawn_timer;
    PowerUpType type;
} PowerUp;

typedef struct
{
    int x;
    int y;
    int width;
    int height;
    int active;
    int respawn_timer;
    int visible_timer;
} HeartPickup;

void init_powerup(PowerUp *powerup);
void update_powerup(PowerUp *powerup);
PowerUpType collect_powerup(PowerUp *powerup, const Player *player);
const char *get_powerup_label(PowerUpType type);
void init_heart_pickup(HeartPickup *heart);
void update_heart_pickup(HeartPickup *heart);
int collect_heart_pickup(HeartPickup *heart, const Player *player);

#endif //SUPER_BULLE_POWERUP_H
