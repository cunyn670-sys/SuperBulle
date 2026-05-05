#ifndef SUPER_BULLE_RENDER_H
#define SUPER_BULLE_RENDER_H

#include <allegro.h>
#include "config.h"
#include "level.h"
#include "player.h"
#include "projectile.h"
#include "bubble.h"
#include "powerup.h"
#include "boss.h"
#include "laser.h"
#include "effects.h"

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
void draw_scrolling_background(BITMAP *buffer, const Star stars[STAR_COUNT], BITMAP *background, int frame_counter);
void draw_background_animation(BITMAP *buffer, int selected_level, int frame_counter);
void draw_ship(BITMAP *buffer, BITMAP *ship, const Player *player);
void draw_projectiles(BITMAP *buffer, const Projectile projectiles[MAX_PROJECTILES],
                      BITMAP *normal_projectile, BITMAP *wide_projectile);
void draw_bubbles(BITMAP *buffer, const Bubble bubbles[MAX_BUBBLES],
                  BITMAP *planet_assets[PLANET_ASSET_COUNT], int selected_level);
void draw_powerup(BITMAP *buffer, const PowerUp *powerup, BITMAP *powerup_sprite);
void draw_heart_pickup(BITMAP *buffer, const HeartPickup *heart, BITMAP *heart_sprite);
void draw_lives(BITMAP *buffer, int lives, int max_lives, BITMAP *heart_sprite);
void draw_powerup_timer(BITMAP *buffer, PowerUpType active_powerup_type, int frames_left);
void draw_vertical_laser(BITMAP *buffer, const VerticalLaser *laser);
void draw_effects(BITMAP *buffer, const Effect effects[MAX_EFFECTS], BITMAP *effect_frames[EFFECT_FRAME_COUNT]);
void draw_combo_message(BITMAP *buffer, int frames_left, int bonus_score);
void draw_arcade_hud(BITMAP *buffer, int selected_level, int score, int target_score,
                     int remaining_seconds, int lives, int max_lives,
                     int boss_phase_active, int boss_hp, int boss_max_hp, int active_bubbles,
                     PowerUpType active_powerup_type, int powerup_frames_left,
                     BITMAP *heart_sprite, int fullscreen_enabled);
void draw_boss(BITMAP *buffer, const Boss *boss, BITMAP *boss_frames[BOSS_FRAME_COUNT]);
void draw_boss_projectiles(BITMAP *buffer, const BossProjectile projectiles[BOSS_MAX_PROJECTILES],
                           BITMAP *boss_projectile_sprite);
void draw_boss_health_bar(BITMAP *buffer, const Boss *boss);
void draw_countdown_screen(BITMAP *buffer, int seconds_left);
void draw_victory_screen(BITMAP *buffer, const Star stars[STAR_COUNT], int score,
                         int selected_level, int remaining_seconds);
void draw_defeat_screen(BITMAP *buffer, const Star stars[STAR_COUNT], int score,
                        int lives, int time_over);
void draw_menu(BITMAP *buffer, const Star stars[STAR_COUNT], int selected_option, int can_continue,
               int current_level, int unlocked_level_count);
void draw_leaderboard(BITMAP *buffer, const Star stars[STAR_COUNT],
                      const int scores[LEADERBOARD_SIZE], const int levels[LEADERBOARD_SIZE]);
void draw_level_select(BITMAP *buffer, const Star stars[STAR_COUNT], int selected_level, int unlocked_level_count);
void draw_rules(BITMAP *buffer, const Star stars[STAR_COUNT]);

#endif //SUPER_BULLE_RENDER_H
