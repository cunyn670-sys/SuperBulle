#ifndef SUPER_BULLE_RENDER_H
#define SUPER_BULLE_RENDER_H

#include <allegro.h>
#include "config.h"
#include "level.h"
#include "player.h"
#include "projectile.h"
#include "bubble.h"

typedef struct
{
    int x;
    int y;
    int speed;
    int color;
} Star;

void init_stars(Star stars[STAR_COUNT]);
void update_stars(Star stars[STAR_COUNT]);
void draw_background(BITMAP *buffer, const Star stars[STAR_COUNT], BITMAP *background);
void draw_ship(BITMAP *buffer, BITMAP *ship, const Player *player);
void draw_projectiles(BITMAP *buffer, const Projectile projectiles[MAX_PROJECTILES]);
void draw_bubbles(BITMAP *buffer, const Bubble bubbles[MAX_BUBBLES]);
void draw_menu(BITMAP *buffer, const Star stars[STAR_COUNT], int selected_option, int can_continue,
               int current_level, int unlocked_level_count);
void draw_level_select(BITMAP *buffer, const Star stars[STAR_COUNT], int selected_level, int unlocked_level_count);
void draw_rules(BITMAP *buffer, const Star stars[STAR_COUNT]);

#endif //SUPER_BULLE_RENDER_H
