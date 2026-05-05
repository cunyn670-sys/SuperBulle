#ifndef SUPER_BULLE_BOSS_H
#define SUPER_BULLE_BOSS_H

#include "config.h"
#include "player.h"
#include "projectile.h"
#include "effects.h"

typedef struct
{
    int x;
    int y;
    int width;
    int height;
    int dx;
    int hp;
    int max_hp;
    int active;
    int defeated;
    int fire_cooldown;
    int animation_frame;
    int hit_flash;
} Boss;

typedef struct
{
    int x;
    int y;
    int width;
    int height;
    int dx;
    int dy;
    int active;
} BossProjectile;

void init_boss(Boss *boss, int level_index);
void reset_boss(Boss *boss);
void reset_boss_projectiles(BossProjectile projectiles[BOSS_MAX_PROJECTILES]);
void update_boss(Boss *boss, BossProjectile projectiles[BOSS_MAX_PROJECTILES], int level_index);
int handle_projectile_boss_collisions(Projectile projectiles[MAX_PROJECTILES], Boss *boss,
                                      Effect effects[MAX_EFFECTS]);
int player_hit_by_boss_attack(const Player *player, const Boss *boss,
                              const BossProjectile projectiles[BOSS_MAX_PROJECTILES]);

#endif //SUPER_BULLE_BOSS_H
