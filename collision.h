#ifndef SUPER_BULLE_COLLISION_H
#define SUPER_BULLE_COLLISION_H

#include "config.h"
#include "level.h"
#include "player.h"
#include "projectile.h"
#include "bubble.h"
#include "effects.h"

int rectangles_overlap(int x1, int y1, int w1, int h1, int x2, int y2, int w2, int h2);
int handle_projectile_bubble_collisions(Projectile projectiles[MAX_PROJECTILES], Bubble bubbles[MAX_BUBBLES],
                                        const LevelConfig *config, Effect effects[MAX_EFFECTS]);
int player_hit_by_bubble(const Player *player, const Bubble bubbles[MAX_BUBBLES]);

#endif //SUPER_BULLE_COLLISION_H
