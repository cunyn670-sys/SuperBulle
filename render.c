#include <stdlib.h>
#include "render.h"

void init_stars(Star stars[STAR_COUNT])
{
    int i;

    /* Creation d'un fond etoile aleatoire. */
    for (i = 0; i < STAR_COUNT; ++i)
    {
        stars[i].x = rand() % SCREEN_WIDTH;
        stars[i].y = rand() % SCREEN_HEIGHT;
        stars[i].speed = 1 + rand() % 3;
        stars[i].color = 180 + rand() % 76;
    }
}

void update_stars(Star stars[STAR_COUNT])
{
    int i;

    /* Les etoiles descendent lentement pour donner une impression de mouvement. */
    for (i = 0; i < STAR_COUNT; ++i)
    {
        stars[i].y += stars[i].speed;
        if (stars[i].y >= SCREEN_HEIGHT)
        {
            stars[i].y = 0;
            stars[i].x = rand() % SCREEN_WIDTH;
        }
    }
}

void draw_background(BITMAP *buffer, const Star stars[STAR_COUNT], BITMAP *background)
{
    int i;

    /* Utilise l'image de fond si elle existe, sinon dessine un fond simple. */
    if (background != NULL)
    {
        stretch_blit(background, buffer, 0, 0, background->w, background->h,
                     0, 0, SCREEN_WIDTH, SCREEN_HEIGHT);
    }
    else
    {
        clear_to_color(buffer, makecol(5, 5, 25));
        rectfill(buffer, 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT / 3, makecol(10, 10, 35));
    }

    if (stars == NULL)
    {
        return;
    }

    for (i = 0; i < STAR_COUNT; ++i)
    {
        putpixel(buffer, stars[i].x, stars[i].y,
                 makecol(stars[i].color, stars[i].color, stars[i].color));
    }
}

void draw_scrolling_background(BITMAP *buffer, const Star stars[STAR_COUNT], BITMAP *background, int frame_counter)
{
    int i;
    int scroll;

    scroll = (frame_counter / 3) % SCREEN_HEIGHT;
    if (background != NULL)
    {
        stretch_blit(background, buffer, 0, 0, background->w, background->h,
                     0, scroll, SCREEN_WIDTH, SCREEN_HEIGHT);
        stretch_blit(background, buffer, 0, 0, background->w, background->h,
                     0, scroll - SCREEN_HEIGHT, SCREEN_WIDTH, SCREEN_HEIGHT);
    }
    else
    {
        clear_to_color(buffer, makecol(2, 4, 14));
        rectfill(buffer, 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT / 3, makecol(3, 9, 26));
    }

    if (stars == NULL)
    {
        return;
    }

    for (i = 0; i < STAR_COUNT; ++i)
    {
        putpixel(buffer, stars[i].x, stars[i].y,
                 makecol(stars[i].color, stars[i].color, stars[i].color));
    }
}

void draw_background_animation(BITMAP *buffer, int selected_level, int frame_counter)
{
    int shift;
    int x;
    int y;

    (void) selected_level;

    shift = (frame_counter / 5) % 220;
    for (y = -shift; y < SCREEN_HEIGHT; y += 220)
    {
        for (x = 44; x < PLAYFIELD_WIDTH; x += 185)
        {
            putpixel(buffer, x + (y % 97), y + 44, makecol(120, 160, 205));
        }
    }

    x = 120 + (frame_counter / 9) % (PLAYFIELD_WIDTH + 180);
    y = 115;
    circlefill(buffer, PLAYFIELD_WIDTH - x, y, 28, makecol(28, 70, 120));
    circlefill(buffer, PLAYFIELD_WIDTH - x + 11, y - 5, 14, makecol(12, 25, 50));

    x = 40 + (frame_counter / 13) % (PLAYFIELD_WIDTH + 240);
    y = 430;
    circlefill(buffer, x - 120, y, 20, makecol(95, 70, 140));
    circlefill(buffer, x - 112, y - 4, 9, makecol(35, 25, 65));

    if (frame_counter % 9 < 5)
    {
        putpixel(buffer, 280, 180 + (frame_counter / 4) % 180, makecol(255, 255, 255));
        putpixel(buffer, 730, 95 + (frame_counter / 6) % 240, makecol(190, 225, 255));
    }
}

static void draw_ship_fallback(BITMAP *buffer, const Player *player)
{
    int center_x;
    int center_y;

    center_x = player->x + player->width / 2;
    center_y = player->y + player->height / 2;

    triangle(buffer,
             center_x, player->y + 2,
             player->x + 16, player->y + player->height - 8,
             player->x + player->width - 16, player->y + player->height - 8,
             makecol(235, 245, 255));
    triangle(buffer,
             center_x, player->y + 10,
             player->x + 26, player->y + player->height - 10,
             player->x + player->width - 26, player->y + player->height - 10,
             makecol(40, 220, 255));
    rectfill(buffer,
             center_x - 8, player->y + 14,
             center_x + 8, player->y + player->height - 8,
             makecol(255, 80, 160));
    triangle(buffer,
             player->x + 10, player->y + player->height - 10,
             player->x + 30, player->y + 22,
             player->x + 34, player->y + player->height - 6,
             makecol(255, 200, 60));
    triangle(buffer,
             player->x + player->width - 10, player->y + player->height - 10,
             player->x + player->width - 30, player->y + 22,
             player->x + player->width - 34, player->y + player->height - 6,
             makecol(255, 200, 60));
    ellipsefill(buffer, center_x, player->y + 18, 10, 6, makecol(255, 245, 140));
    ellipse(buffer, center_x, player->y + 18, 10, 6, makecol(255, 255, 255));
    triangle(buffer,
             center_x - 10, player->y + player->height - 2,
             center_x - 4, player->y + player->height - 16,
             center_x - 1, player->y + player->height - 2,
             makecol(255, 170, 0));
    triangle(buffer,
             center_x + 1, player->y + player->height - 2,
             center_x + 4, player->y + player->height - 16,
             center_x + 10, player->y + player->height - 2,
             makecol(255, 100, 0));
}

void draw_ship(BITMAP *buffer, BITMAP *ship, const Player *player)
{
    if (ship != NULL)
    {
        stretch_sprite(buffer, ship, player->x, player->y, player->width, player->height);
        return;
    }

    draw_ship_fallback(buffer, player);
}

void draw_projectiles(BITMAP *buffer, const Projectile projectiles[MAX_PROJECTILES],
                      BITMAP *normal_projectile, BITMAP *wide_projectile)
{
    int i;
    int outer_color;
    int inner_color;
    BITMAP *sprite;

    /* Dessine tous les tirs actuellement actifs. */
    for (i = 0; i < MAX_PROJECTILES; ++i)
    {
        if (projectiles[i].active)
        {
            sprite = projectiles[i].powered ? wide_projectile : normal_projectile;
            if (sprite != NULL)
            {
                stretch_sprite(buffer, sprite,
                               projectiles[i].x, projectiles[i].y,
                               projectiles[i].width, projectiles[i].height);
                continue;
            }

            outer_color = projectiles[i].powered ? makecol(80, 245, 255) : makecol(255, 80, 80);
            inner_color = projectiles[i].powered ? makecol(255, 255, 255) : makecol(255, 220, 120);
            rectfill(buffer,
                     projectiles[i].x,
                     projectiles[i].y,
                     projectiles[i].x + projectiles[i].width - 1,
                     projectiles[i].y + projectiles[i].height - 1,
                     outer_color);
            rectfill(buffer,
                     projectiles[i].x + 1,
                     projectiles[i].y + 2,
                     projectiles[i].x + projectiles[i].width - 2,
                     projectiles[i].y + projectiles[i].height - 2,
                     inner_color);
        }
    }
}

void draw_powerup(BITMAP *buffer, const PowerUp *powerup, BITMAP *powerup_sprite)
{
    int center_x;
    int center_y;

    if (powerup == NULL || !powerup->active)
    {
        return;
    }

    if (powerup_sprite != NULL)
    {
        stretch_sprite(buffer, powerup_sprite, powerup->x, powerup->y, powerup->width, powerup->height);
        return;
    }

    center_x = powerup->x + powerup->width / 2;
    center_y = powerup->y + powerup->height / 2;

    rectfill(buffer, powerup->x + 4, powerup->y + 7,
             powerup->x + powerup->width - 5, powerup->y + powerup->height - 3,
             makecol(35, 45, 80));
    circlefill(buffer, center_x, center_y, powerup->height / 2, makecol(255, 215, 70));
    circlefill(buffer, center_x - 4, center_y - 4, powerup->height / 4, makecol(255, 250, 170));
    circle(buffer, center_x, center_y, powerup->height / 2, makecol(255, 255, 255));
    textprintf_centre_ex(buffer, font, center_x, center_y - 4, makecol(35, 45, 80), -1, "XL");
}

static void draw_heart_fallback(BITMAP *buffer, int x, int y, int width, int height)
{
    int center_x;

    center_x = x + width / 2;
    circlefill(buffer, x + width / 3, y + height / 3, width / 4, makecol(255, 60, 90));
    circlefill(buffer, x + (width * 2) / 3, y + height / 3, width / 4, makecol(255, 60, 90));
    triangle(buffer,
             x + 2, y + height / 3,
             x + width - 2, y + height / 3,
             center_x, y + height - 2,
             makecol(255, 60, 90));
    circle(buffer, x + width / 3, y + height / 3, width / 4, makecol(255, 255, 255));
    circle(buffer, x + (width * 2) / 3, y + height / 3, width / 4, makecol(255, 255, 255));
}

void draw_heart_pickup(BITMAP *buffer, const HeartPickup *heart, BITMAP *heart_sprite)
{
    if (heart == NULL || !heart->active)
    {
        return;
    }

    if (heart_sprite != NULL)
    {
        stretch_sprite(buffer, heart_sprite, heart->x, heart->y, heart->width, heart->height);
        return;
    }

    draw_heart_fallback(buffer, heart->x, heart->y, heart->width, heart->height);
}

void draw_lives(BITMAP *buffer, int lives, int max_lives, BITMAP *heart_sprite)
{
    int i;
    int x;
    int y;
    int color;

    x = 10;
    y = 122;
    textprintf_ex(buffer, font, x, y, makecol(255, 255, 255), -1, "Vies :");

    for (i = 0; i < max_lives; ++i)
    {
        if (i >= lives)
        {
            color = makecol(80, 80, 90);
            rect(buffer, x + 48 + i * 18, y - 1, x + 61 + i * 18, y + 10, color);
            continue;
        }

        if (heart_sprite != NULL)
        {
            stretch_sprite(buffer, heart_sprite, x + 48 + i * 18, y - 5, 16, 15);
        }
        else
        {
            draw_heart_fallback(buffer, x + 48 + i * 18, y - 5, 16, 15);
        }
    }
}

void draw_powerup_timer(BITMAP *buffer, PowerUpType active_powerup_type, int frames_left)
{
    int x;
    int y;
    int width;
    int height;
    int filled_width;
    int seconds_left;

    if (active_powerup_type == POWERUP_NONE || frames_left <= 0)
    {
        return;
    }

    x = SCREEN_WIDTH - 210;
    y = 18;
    width = 180;
    height = 14;
    filled_width = width * frames_left / POWERUP_DURATION_FRAMES;
    if (filled_width < 1)
    {
        filled_width = 1;
    }
    if (filled_width > width)
    {
        filled_width = width;
    }
    seconds_left = (frames_left + 59) / 60;

    textprintf_ex(buffer, font, x, y - 12, makecol(255, 255, 255), -1,
                  "%s : %ds", get_powerup_label(active_powerup_type), seconds_left);
    rectfill(buffer, x, y, x + width, y + height, makecol(25, 30, 45));
    rectfill(buffer, x + 1, y + 1, x + filled_width, y + height - 1, makecol(80, 245, 255));
    rect(buffer, x, y, x + width, y + height, makecol(255, 255, 255));
}

void draw_vertical_laser(BITMAP *buffer, const VerticalLaser *laser)
{
    int i;
    int top_y;
    int bottom_y;
    int pulse;
    int warning_width;
    int core_width;
    int spark_x;

    if (laser == NULL || laser->state == LASER_IDLE)
    {
        return;
    }

    top_y = 70;
    bottom_y = SCREEN_HEIGHT - 26;
    warning_width = LASER_HIT_RADIUS + 8;
    if (laser->state == LASER_WARNING)
    {
        pulse = laser->timer % 14 < 7 ? makecol(255, 80, 190) : makecol(90, 235, 255);

        for (i = top_y; i < bottom_y; i += 24)
        {
            vline(buffer, laser->x, i, i + 11, pulse);
            putpixel(buffer, laser->x - warning_width, i + 5, makecol(70, 180, 210));
            putpixel(buffer, laser->x + warning_width, i + 5, makecol(255, 120, 210));
        }
        hline(buffer, laser->x - warning_width, top_y - 3,
              laser->x + warning_width, pulse);
        hline(buffer, laser->x - warning_width, bottom_y + 3,
              laser->x + warning_width, pulse);
        triangle(buffer, laser->x - 5, top_y - 10,
                 laser->x + 5, top_y - 10,
                 laser->x, top_y - 2, pulse);
        triangle(buffer, laser->x - 5, bottom_y + 10,
                 laser->x + 5, bottom_y + 10,
                 laser->x, bottom_y + 2, pulse);
        return;
    }

    core_width = 2;
    line(buffer, laser->x - LASER_HIT_RADIUS, top_y,
         laser->x - LASER_HIT_RADIUS, bottom_y, makecol(42, 110, 150));
    line(buffer, laser->x + LASER_HIT_RADIUS, top_y,
         laser->x + LASER_HIT_RADIUS, bottom_y, makecol(145, 50, 120));
    rectfill(buffer, laser->x - 4, top_y,
             laser->x + 4, bottom_y, makecol(45, 215, 255));
    rectfill(buffer, laser->x - core_width, top_y,
             laser->x + core_width, bottom_y, makecol(255, 255, 255));

    for (i = top_y + 10; i < bottom_y; i += 32)
    {
        spark_x = laser->x + ((i / 32 + laser->timer) % 2 == 0 ? -8 : 8);
        line(buffer, laser->x, i, spark_x, i + 9, makecol(255, 80, 200));
        line(buffer, laser->x, i + 12, laser->x - (spark_x - laser->x), i + 21,
             makecol(100, 245, 255));
    }
}

void draw_effects(BITMAP *buffer, const Effect effects[MAX_EFFECTS], BITMAP *effect_frames[EFFECT_FRAME_COUNT])
{
    int i;
    int frame;
    int center_x;
    int center_y;
    int radius;
    BITMAP *sprite;

    for (i = 0; i < MAX_EFFECTS; ++i)
    {
        if (!effects[i].active)
        {
            continue;
        }

        frame = effects[i].frame;
        if (frame < 0)
        {
            frame = 0;
        }
        if (frame >= EFFECT_FRAME_COUNT)
        {
            frame = EFFECT_FRAME_COUNT - 1;
        }

        sprite = effect_frames != NULL ? effect_frames[frame] : NULL;
        if (sprite != NULL)
        {
            stretch_sprite(buffer, sprite, effects[i].x, effects[i].y, effects[i].size, effects[i].size);
            continue;
        }

        center_x = effects[i].x + effects[i].size / 2;
        center_y = effects[i].y + effects[i].size / 2;
        radius = effects[i].size * (frame + 1) / (EFFECT_FRAME_COUNT * 2);
        circle(buffer, center_x, center_y, radius, makecol(255, 230, 120));
        circle(buffer, center_x, center_y, radius / 2, makecol(255, 80, 55));
    }
}

void draw_combo_message(BITMAP *buffer, int frames_left, int bonus_score)
{
    int width;
    int x;
    int y;
    int color;

    if (frames_left <= 0)
    {
        return;
    }

    width = 310;
    x = PLAYFIELD_WIDTH / 2 - width / 2;
    y = 108;
    color = frames_left % 18 < 9 ? makecol(255, 230, 110) : makecol(130, 235, 255);

    rectfill(buffer, x, y, x + width, y + 58, makecol(12, 18, 28));
    rect(buffer, x, y, x + width, y + 58, color);
    rect(buffer, x + 4, y + 4, x + width - 4, y + 54, makecol(70, 110, 150));
    textprintf_centre_ex(buffer, font, PLAYFIELD_WIDTH / 2, y + 17, color, -1, "COMBO x3");
    textprintf_centre_ex(buffer, font, PLAYFIELD_WIDTH / 2, y + 36, makecol(245, 248, 255), -1,
                         "+%d points", bonus_score);
}

static void draw_arcade_bar(BITMAP *buffer, int x, int y, int width, int height,
                            int value, int max_value, int color)
{
    int filled_width;

    if (max_value <= 0)
    {
        max_value = 1;
    }
    if (value < 0)
    {
        value = 0;
    }
    if (value > max_value)
    {
        value = max_value;
    }

    filled_width = (width - 2) * value / max_value;
    rectfill(buffer, x, y, x + width, y + height, makecol(12, 15, 24));
    if (filled_width > 0)
    {
        rectfill(buffer, x + 1, y + 1, x + filled_width, y + height - 1, color);
    }
    rect(buffer, x, y, x + width, y + height, makecol(120, 170, 210));
}

void draw_arcade_hud(BITMAP *buffer, int selected_level, int score, int target_score,
                     int remaining_seconds, int lives, int max_lives,
                     int boss_phase_active, int boss_hp, int boss_max_hp, int active_bubbles,
                     PowerUpType active_powerup_type, int powerup_frames_left,
                     BITMAP *heart_sprite, int fullscreen_enabled)
{
    int x;
    int y;
    int i;
    int seconds_left;

    x = HUD_PANEL_X;

    rectfill(buffer, x, 0, SCREEN_WIDTH, SCREEN_HEIGHT, makecol(5, 7, 13));
    rectfill(buffer, x + 6, 8, SCREEN_WIDTH - 7, SCREEN_HEIGHT - 9, makecol(12, 16, 28));
    rect(buffer, x + 6, 8, SCREEN_WIDTH - 7, SCREEN_HEIGHT - 9, makecol(80, 140, 190));
    line(buffer, x, 0, x, SCREEN_HEIGHT, makecol(120, 220, 255));
    line(buffer, x + 3, 0, x + 3, SCREEN_HEIGHT, makecol(255, 80, 60));

    textprintf_centre_ex(buffer, font, x + HUD_PANEL_WIDTH / 2, 28,
                         makecol(255, 230, 120), -1, "SUPER BULLE");
    textprintf_centre_ex(buffer, font, x + HUD_PANEL_WIDTH / 2, 45,
                         makecol(140, 220, 255), -1, "ARCADE");

    y = 78;
    textprintf_ex(buffer, font, x + 16, y, makecol(220, 220, 220), -1,
                  "Mission");
    textprintf_ex(buffer, font, x + 16, y + 18, makecol(255, 255, 255), -1,
                  "Chapitre %d", get_level_chapter(selected_level));
    textprintf_ex(buffer, font, x + 16, y + 34, makecol(255, 255, 255), -1,
                  "Niveau %d/%d", get_level_number_in_chapter(selected_level), TOTAL_LEVELS);

    y = 140;
    textprintf_ex(buffer, font, x + 16, y, makecol(220, 220, 220), -1, "Score");
    textprintf_ex(buffer, font, x + 16, y + 18, makecol(255, 255, 255), -1,
                  "%d / %d", score, target_score);
    draw_arcade_bar(buffer, x + 16, y + 34, HUD_PANEL_WIDTH - 32, 12,
                    score, target_score, makecol(120, 255, 180));

    y = 202;
    textprintf_ex(buffer, font, x + 16, y, makecol(220, 220, 220), -1, "Temps");
    textprintf_ex(buffer, font, x + 16, y + 18,
                  remaining_seconds <= 10 ? makecol(255, 90, 70) : makecol(255, 255, 255), -1,
                  "%02d:%02d", remaining_seconds / 60, remaining_seconds % 60);

    y = 252;
    textprintf_ex(buffer, font, x + 16, y, makecol(220, 220, 220), -1, "Vies");
    for (i = 0; i < max_lives; ++i)
    {
        if (i < lives)
        {
            if (heart_sprite != NULL)
            {
                stretch_sprite(buffer, heart_sprite, x + 16 + i * 24, y + 18, 18, 17);
            }
            else
            {
                draw_heart_fallback(buffer, x + 16 + i * 24, y + 18, 18, 17);
            }
        }
        else
        {
            rect(buffer, x + 18 + i * 24, y + 20, x + 31 + i * 24, y + 32, makecol(70, 75, 88));
        }
    }

    y = 312;
    if (boss_phase_active)
    {
        textprintf_ex(buffer, font, x + 16, y, makecol(255, 230, 120), -1, "Boss final");
        textprintf_ex(buffer, font, x + 16, y + 18, makecol(255, 255, 255), -1,
                      "Blindage %d/%d", boss_hp, boss_max_hp);
        draw_arcade_bar(buffer, x + 16, y + 34, HUD_PANEL_WIDTH - 32, 12,
                        boss_hp, boss_max_hp, makecol(255, 80, 70));
    }
    else
    {
        textprintf_ex(buffer, font, x + 16, y, makecol(220, 220, 220), -1, "Objectif");
        textprintf_ex(buffer, font, x + 16, y + 18, makecol(255, 255, 255), -1,
                      "Bulles: %d", active_bubbles);
        textprintf_ex(buffer, font, x + 16, y + 34, makecol(180, 220, 255), -1,
                      level_has_boss(selected_level) ? "Puis boss final" : "Score objectif");
    }

    y = 382;
    textprintf_ex(buffer, font, x + 16, y, makecol(220, 220, 220), -1, "Bonus");
    if (active_powerup_type != POWERUP_NONE && powerup_frames_left > 0)
    {
        seconds_left = (powerup_frames_left + 59) / 60;
        textprintf_ex(buffer, font, x + 16, y + 18, makecol(255, 255, 255), -1,
                      "%s %ds", get_powerup_label(active_powerup_type), seconds_left);
        draw_arcade_bar(buffer, x + 16, y + 34, HUD_PANEL_WIDTH - 32, 12,
                        powerup_frames_left, POWERUP_DURATION_FRAMES, makecol(80, 245, 255));
    }
    else
    {
        textprintf_ex(buffer, font, x + 16, y + 18, makecol(130, 140, 150), -1,
                      "Aucun");
        draw_arcade_bar(buffer, x + 16, y + 34, HUD_PANEL_WIDTH - 32, 12,
                        0, POWERUP_DURATION_FRAMES, makecol(80, 245, 255));
    }

    y = 470;
    textprintf_ex(buffer, font, x + 16, y, makecol(220, 220, 220), -1, "Commandes");
    textprintf_ex(buffer, font, x + 16, y + 18, makecol(255, 255, 255), -1, "Q/D bouger");
    textprintf_ex(buffer, font, x + 16, y + 34, makecol(255, 255, 255), -1, "Espace tirer");
    textprintf_ex(buffer, font, x + 16, y + 50, makecol(255, 255, 255), -1, "Echap menu");
    textprintf_ex(buffer, font, x + 16, y + 66,
                  fullscreen_enabled ? makecol(120, 255, 180) : makecol(180, 220, 255), -1,
                  "F11 plein ecran");
    textprintf_ex(buffer, font, x + 16, y + 82, makecol(120, 245, 255), -1, "Rayon plasma fin");
}

static void draw_boss_fallback(BITMAP *buffer, const Boss *boss)
{
    int center_x;
    int body_color;
    int glow_color;

    center_x = boss->x + boss->width / 2;
    body_color = boss->hit_flash > 0 ? makecol(255, 180, 180) : makecol(160, 170, 185);
    glow_color = boss->animation_frame % 16 < 8 ? makecol(255, 80, 40) : makecol(255, 170, 50);

    triangle(buffer,
             center_x, boss->y + boss->height - 4,
             boss->x + 12, boss->y + 12,
             boss->x + boss->width - 12, boss->y + 12,
             body_color);
    rectfill(buffer, boss->x + 34, boss->y + 25,
             boss->x + boss->width - 34, boss->y + boss->height - 24,
             makecol(80, 90, 110));
    rectfill(buffer, boss->x + 22, boss->y + 36,
             boss->x + 48, boss->y + boss->height - 8,
             makecol(120, 130, 150));
    rectfill(buffer, boss->x + boss->width - 48, boss->y + 36,
             boss->x + boss->width - 22, boss->y + boss->height - 8,
             makecol(120, 130, 150));
    circlefill(buffer, center_x, boss->y + 28, 10, makecol(30, 240, 255));
    circle(buffer, center_x, boss->y + 28, 10, makecol(255, 255, 255));
    triangle(buffer,
             boss->x + 28, boss->y + 9,
             boss->x + 48, boss->y + 9,
             boss->x + 38, boss->y,
             glow_color);
    triangle(buffer,
             boss->x + boss->width - 48, boss->y + 9,
             boss->x + boss->width - 28, boss->y + 9,
             boss->x + boss->width - 38, boss->y,
             glow_color);
}

void draw_boss(BITMAP *buffer, const Boss *boss, BITMAP *boss_frames[BOSS_FRAME_COUNT])
{
    int frame_index;
    BITMAP *sprite;

    if (boss == NULL || !boss->active)
    {
        return;
    }

    frame_index = (boss->animation_frame / 8) % BOSS_FRAME_COUNT;
    sprite = boss_frames != NULL ? boss_frames[frame_index] : NULL;
    if (sprite != NULL)
    {
        stretch_sprite(buffer, sprite, boss->x, boss->y, boss->width, boss->height);
        if (boss->hit_flash > 0)
        {
            rect(buffer, boss->x, boss->y, boss->x + boss->width, boss->y + boss->height,
                 makecol(255, 80, 80));
        }
        return;
    }

    draw_boss_fallback(buffer, boss);
}

void draw_boss_projectiles(BITMAP *buffer, const BossProjectile projectiles[BOSS_MAX_PROJECTILES],
                           BITMAP *boss_projectile_sprite)
{
    int i;

    for (i = 0; i < BOSS_MAX_PROJECTILES; ++i)
    {
        if (!projectiles[i].active)
        {
            continue;
        }

        if (boss_projectile_sprite != NULL)
        {
            stretch_sprite(buffer, boss_projectile_sprite,
                           projectiles[i].x, projectiles[i].y,
                           projectiles[i].width, projectiles[i].height);
        }
        else
        {
            rectfill(buffer, projectiles[i].x, projectiles[i].y,
                     projectiles[i].x + projectiles[i].width - 1,
                     projectiles[i].y + projectiles[i].height - 1,
                     makecol(255, 40, 40));
            rectfill(buffer, projectiles[i].x + 2, projectiles[i].y + 2,
                     projectiles[i].x + projectiles[i].width - 3,
                     projectiles[i].y + projectiles[i].height - 2,
                     makecol(255, 210, 210));
        }
    }
}

void draw_boss_health_bar(BITMAP *buffer, const Boss *boss)
{
    int x;
    int y;
    int width;
    int height;
    int filled_width;

    if (boss == NULL || !boss->active || boss->max_hp <= 0)
    {
        return;
    }

    x = SCREEN_WIDTH / 2 - 170;
    y = 42;
    width = 340;
    height = 12;
    filled_width = width * boss->hp / boss->max_hp;

    textprintf_centre_ex(buffer, font, SCREEN_WIDTH / 2, y - 15, makecol(255, 230, 120), -1,
                         "Croiseur final");
    rectfill(buffer, x, y, x + width, y + height, makecol(30, 20, 28));
    rectfill(buffer, x + 1, y + 1, x + filled_width, y + height - 1, makecol(255, 70, 70));
    rect(buffer, x, y, x + width, y + height, makecol(255, 255, 255));
}

void draw_countdown_screen(BITMAP *buffer, int seconds_left)
{
    if (seconds_left < 1)
    {
        seconds_left = 1;
    }

    rectfill(buffer, 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, makecol(0, 0, 0));
    textprintf_centre_ex(buffer, font, SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 - 45,
                         makecol(255, 230, 120), -1, "Mission imminente");
    textprintf_centre_ex(buffer, font, SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 - 5,
                         makecol(120, 255, 180), -1, "%d", seconds_left);
    textprintf_centre_ex(buffer, font, SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 + 35,
                         makecol(220, 220, 220), -1, "Prepare-toi");
}

void draw_victory_screen(BITMAP *buffer, const Star stars[STAR_COUNT], int score,
                         int selected_level, int remaining_seconds)
{
    draw_background(buffer, stars, NULL);
    textprintf_centre_ex(buffer, font, SCREEN_WIDTH / 2, 145,
                         makecol(120, 255, 180), -1, "VICTOIRE");
    textprintf_centre_ex(buffer, font, SCREEN_WIDTH / 2, 195,
                         makecol(255, 255, 255), -1,
                         level_has_boss(selected_level) ? "Croiseur final detruit" : "Secteur securise");
    textprintf_centre_ex(buffer, font, SCREEN_WIDTH / 2, 225,
                         makecol(255, 255, 255), -1, "Mission %d terminee", selected_level + 1);
    textprintf_centre_ex(buffer, font, SCREEN_WIDTH / 2, 255,
                         makecol(255, 230, 120), -1, "Score : %d", score);
    textprintf_centre_ex(buffer, font, SCREEN_WIDTH / 2, 285,
                         makecol(180, 220, 255), -1, "Temps restant : %02d:%02d",
                         remaining_seconds / 60, remaining_seconds % 60);
    textprintf_centre_ex(buffer, font, SCREEN_WIDTH / 2, 355,
                         makecol(220, 220, 220), -1, "Entree pour revenir au menu");
}

void draw_defeat_screen(BITMAP *buffer, const Star stars[STAR_COUNT], int score,
                        int lives, int time_over)
{
    draw_background(buffer, stars, NULL);
    textprintf_centre_ex(buffer, font, SCREEN_WIDTH / 2, 145,
                         makecol(255, 80, 80), -1, "DEFAITE");
    textprintf_centre_ex(buffer, font, SCREEN_WIDTH / 2, 195,
                         makecol(255, 255, 255), -1,
                         time_over ? "Temps ecoule" : "Vaisseau neutralise");
    textprintf_centre_ex(buffer, font, SCREEN_WIDTH / 2, 235,
                         makecol(255, 230, 120), -1, "Score : %d", score);
    textprintf_centre_ex(buffer, font, SCREEN_WIDTH / 2, 265,
                         makecol(220, 220, 220), -1, "Vies restantes : %d", lives);
    textprintf_centre_ex(buffer, font, SCREEN_WIDTH / 2, 335,
                         makecol(220, 220, 220), -1, "Entree pour revenir au menu");
}

static void draw_bubble(BITMAP *buffer, int bubble_x, int bubble_y, int bubble_width)
{
    int radius;
    int center_x;
    int center_y;
    int color_seed;
    int red;
    int green;
    int blue;

    /* Chaque bulle ressemble a une petite planete retro coloree. */
    radius = bubble_width / 2;
    center_x = bubble_x + radius;
    center_y = bubble_y + radius;
    color_seed = (bubble_x / 7 + bubble_y / 11 + bubble_width * 3) % 3;

    if (color_seed == 0)
    {
        red = 255;
        green = 120;
        blue = 90;
    }
    else if (color_seed == 1)
    {
        red = 90;
        green = 230;
        blue = 255;
    }
    else
    {
        red = 180;
        green = 120;
        blue = 255;
    }

    circlefill(buffer, center_x, center_y, radius, makecol(red, green, blue));
    circlefill(buffer, center_x - radius / 4, center_y - radius / 5, radius / 2,
               makecol((red + 255) / 2, (green + 255) / 2, (blue + 255) / 2));
    ellipse(buffer, center_x, center_y + radius / 6, radius + radius / 4, radius / 3,
            makecol(255, 230, 170));
    line(buffer, center_x - radius / 2, center_y + radius / 5,
         center_x + radius / 2, center_y + radius / 3,
         makecol(255, 240, 200));
    circle(buffer, center_x, center_y, radius, makecol(255, 255, 255));
    circlefill(buffer, center_x - radius / 3, center_y - radius / 3, radius / 5, makecol(255, 255, 255));
}

void draw_bubbles(BITMAP *buffer, const Bubble bubbles[MAX_BUBBLES],
                  BITMAP *planet_assets[PLANET_ASSET_COUNT], int selected_level)
{
    int i;
    int style_index;
    BITMAP *planet_sprite;

    /* Parcourt toutes les bulles visibles et les affiche. */
    for (i = 0; i < MAX_BUBBLES; ++i)
    {
        if (bubbles[i].active)
        {
            style_index = get_level_chapter(selected_level) - 1;
            if (style_index < 0)
            {
                style_index = 0;
            }
            if (style_index >= PLANET_ASSET_COUNT)
            {
                style_index = PLANET_ASSET_COUNT - 1;
            }
            planet_sprite = planet_assets != NULL ? planet_assets[style_index] : NULL;
            if (planet_sprite != NULL)
            {
                stretch_sprite(buffer, planet_sprite, bubbles[i].x, bubbles[i].y,
                               bubbles[i].width, bubbles[i].height);
                continue;
            }

            draw_bubble(buffer, bubbles[i].x, bubbles[i].y, bubbles[i].width);
        }
    }
}

static void draw_menu_card(BITMAP *buffer, int x, int y, int width, int height,
                           const char *label, const char *detail, int selected, int enabled)
{
    int fill_color;
    int border_color;
    int text_color;

    fill_color = enabled ? makecol(18, 25, 38) : makecol(24, 25, 30);
    border_color = selected ? makecol(120, 235, 255) : makecol(70, 92, 120);
    text_color = enabled ? makecol(245, 248, 255) : makecol(115, 118, 128);

    rectfill(buffer, x, y, x + width, y + height, fill_color);
    rect(buffer, x, y, x + width, y + height, border_color);
    rect(buffer, x + 3, y + 3, x + width - 3, y + height - 3,
         selected ? makecol(255, 210, 90) : makecol(32, 44, 62));
    rectfill(buffer, x + 1, y + 1, x + width - 1, y + 9,
             selected ? makecol(120, 235, 255) : makecol(42, 58, 82));
    textprintf_centre_ex(buffer, font, x + width / 2, y + 38, text_color, -1, "%s", label);
    textprintf_centre_ex(buffer, font, x + width / 2, y + 64,
                         enabled ? makecol(175, 195, 220) : makecol(90, 92, 100), -1, "%s", detail);
}

void draw_menu(BITMAP *buffer, const Star stars[STAR_COUNT], int selected_option, int can_continue,
               int current_level, int unlocked_level_count)
{
    int card_width;
    int card_height;
    int gap;
    int start_x;
    int start_y;
    int row;
    int col;
    int x;
    int y;

    (void) unlocked_level_count;

    draw_background(buffer, stars, NULL);
    rectfill(buffer, SCREEN_WIDTH / 2 - 320, 68, SCREEN_WIDTH / 2 + 320, 126, makecol(10, 16, 28));
    rect(buffer, SCREEN_WIDTH / 2 - 320, 68, SCREEN_WIDTH / 2 + 320, 126, makecol(80, 140, 190));
    textprintf_centre_ex(buffer, font, SCREEN_WIDTH / 2, 88, makecol(255, 245, 210), -1,
                         "SUPER BULLE");
    textprintf_centre_ex(buffer, font, SCREEN_WIDTH / 2, 108, makecol(140, 220, 255), -1,
                         "MISSIONS STELLAIRES");

    card_width = 360;
    card_height = 112;
    gap = 34;
    start_x = SCREEN_WIDTH / 2 - card_width - gap / 2;
    start_y = 205;

    for (row = 0; row < 2; ++row)
    {
        for (col = 0; col < 2; ++col)
        {
            x = start_x + col * (card_width + gap);
            y = start_y + row * (card_height + gap);
            if (row == 0 && col == 0)
            {
                draw_menu_card(buffer, x, y, card_width, card_height, "Nouvelle partie",
                               "Lancer la mission choisie", selected_option == 0, 1);
            }
            else if (row == 0 && col == 1)
            {
                draw_menu_card(buffer, x, y, card_width, card_height, "Continuer",
                               can_continue ? "Reprendre ou relancer" : "Aucune partie", selected_option == 1,
                               can_continue);
            }
            else if (row == 1 && col == 0)
            {
                draw_menu_card(buffer, x, y, card_width, card_height, "Niveaux",
                               "Choisir un chapitre", selected_option == 2, 1);
            }
            else
            {
                draw_menu_card(buffer, x, y, card_width, card_height, "Classement",
                               "Meilleurs scores", selected_option == 3, 1);
            }
        }
    }

    textprintf_centre_ex(buffer, font, SCREEN_WIDTH / 2, 540, makecol(220, 225, 235), -1,
                         "Chapitre %d - niveau %d / %d",
                         get_level_chapter(current_level), get_level_number_in_chapter(current_level), TOTAL_LEVELS);
    textprintf_centre_ex(buffer, font, SCREEN_WIDTH / 2, 568, makecol(160, 180, 205), -1,
                         "Fleches pour choisir - Entree valider - Echap quitter - F11 plein ecran");
}

void draw_leaderboard(BITMAP *buffer, const Star stars[STAR_COUNT],
                      const int scores[LEADERBOARD_SIZE], const int levels[LEADERBOARD_SIZE])
{
    int i;
    int x;
    int y;

    draw_background(buffer, stars, NULL);
    rectfill(buffer, SCREEN_WIDTH / 2 - 300, 92, SCREEN_WIDTH / 2 + 300, 132, makecol(10, 16, 28));
    rect(buffer, SCREEN_WIDTH / 2 - 300, 92, SCREEN_WIDTH / 2 + 300, 132, makecol(80, 140, 190));
    textprintf_centre_ex(buffer, font, SCREEN_WIDTH / 2, 108, makecol(255, 245, 210), -1,
                         "CLASSEMENT");

    x = SCREEN_WIDTH / 2 - 260;
    y = 178;
    for (i = 0; i < LEADERBOARD_SIZE; ++i)
    {
        rectfill(buffer, x, y + i * 70, x + 520, y + i * 70 + 48,
                 i == 0 ? makecol(32, 34, 28) : makecol(16, 22, 34));
        rect(buffer, x, y + i * 70, x + 520, y + i * 70 + 48,
             i == 0 ? makecol(255, 210, 90) : makecol(70, 92, 120));
        if (scores[i] > 0)
        {
            textprintf_ex(buffer, font, x + 24, y + i * 70 + 17, makecol(245, 248, 255), -1,
                          "%d.", i + 1);
            textprintf_ex(buffer, font, x + 95, y + i * 70 + 17, makecol(245, 248, 255), -1,
                          "%d points", scores[i]);
            textprintf_ex(buffer, font, x + 350, y + i * 70 + 17, makecol(170, 210, 255), -1,
                          "Niveau %d", levels[i] + 1);
        }
        else
        {
            textprintf_centre_ex(buffer, font, x + 260, y + i * 70 + 17, makecol(120, 130, 145), -1,
                                 "Emplacement vide");
        }
    }

    textprintf_centre_ex(buffer, font, SCREEN_WIDTH / 2, SCREEN_HEIGHT - 88, makecol(220, 225, 235), -1,
                         "Entree ou Echap pour revenir");
}

void draw_level_select(BITMAP *buffer, const Star stars[STAR_COUNT], int selected_level, int unlocked_level_count)
{
    int chapter;
    int level;
    int level_index;
    int color;
    int x;
    int y;

    /* Les niveaux verrouilles sont affiches en grise pour guider le joueur. */
    draw_background(buffer, stars, NULL);
    textprintf_centre_ex(buffer, font, SCREEN_WIDTH / 2, 110, makecol(255, 230, 120), -1, "CHOIX DE LA MISSION");
    textprintf_centre_ex(buffer, font, SCREEN_WIDTH / 2, 150, makecol(220, 220, 220), -1,
                         "Tous les secteurs sont accessibles");

    for (chapter = 0; chapter < TOTAL_CHAPTERS; ++chapter)
    {
        x = SCREEN_WIDTH / 2 - 360 + chapter * 360;
        textprintf_centre_ex(buffer, font, x, 195, makecol(255, 230, 120), -1,
                             "Chapitre %d", chapter + 1);
        textprintf_centre_ex(buffer, font, x, 212, makecol(180, 220, 255), -1,
                             "%s", get_chapter_name(chapter * LEVELS_PER_CHAPTER));

        for (level = 0; level < LEVELS_PER_CHAPTER; ++level)
        {
            level_index = chapter * LEVELS_PER_CHAPTER + level;
            y = 250 + level * 34;

            if (level_index == selected_level)
            {
                color = makecol(120, 255, 180);
            }
            else if (level_index < unlocked_level_count)
            {
                color = makecol(220, 220, 220);
            }
            else
            {
                color = makecol(120, 120, 120);
            }

            if (level_index < unlocked_level_count)
            {
                textprintf_centre_ex(buffer, font, x, y, color, -1,
                                     level_has_boss(level_index) ? "Niveau %d - boss" : "Niveau %d", level + 1);
            }
            else
            {
                textprintf_centre_ex(buffer, font, x, y, color, -1,
                                     "Niveau %d - verrouille", level + 1);
            }
        }
    }

    textprintf_centre_ex(buffer, font, SCREEN_WIDTH / 2, 470, makecol(220, 220, 220), -1,
                         "Haut/bas ou gauche/droite pour choisir");
    textprintf_centre_ex(buffer, font, SCREEN_WIDTH / 2, 495, makecol(220, 220, 220), -1,
                         "Entree pour lancer - Echap pour revenir");
}

void draw_rules(BITMAP *buffer, const Star stars[STAR_COUNT])
{
    int text_color;

    /* Resume rapide des commandes et des regles du jeu. */
    text_color = makecol(220, 220, 220);
    draw_background(buffer, stars, NULL);
    textprintf_centre_ex(buffer, font, SCREEN_WIDTH / 2, 110, makecol(255, 230, 120), -1, "REGLES");
    textprintf_ex(buffer, font, 120, 165, text_color, -1, "- Pilote le chasseur avec Q et D");
    textprintf_ex(buffer, font, 120, 190, text_color, -1, "- Appuie sur espace pour tirer");
    textprintf_ex(buffer, font, 120, 215, text_color, -1, "- F11 bascule le plein ecran");
    textprintf_ex(buffer, font, 120, 240, text_color, -1, "- Ramasse une capsule jaune au sol pour activer le tir large");
    textprintf_ex(buffer, font, 120, 265, text_color, -1, "- Le tir large dure 5 secondes et utilise une barre de temps");
    textprintf_ex(buffer, font, 120, 290, text_color, -1, "- Tu as 3 vies au debut de chaque mission");
    textprintf_ex(buffer, font, 120, 315, text_color, -1, "- Un coeur tres rare apparait seulement 1 seconde et donne une vie");
    textprintf_ex(buffer, font, 120, 340, text_color, -1, "- Une bulle touchee se divise en deux plus petites");
    textprintf_ex(buffer, font, 120, 365, text_color, -1, "- Si une bulle ou un tir te touche, tu perds une vie");
    textprintf_ex(buffer, font, 120, 390, text_color, -1, "- Le rayon plasma est annonce puis retire une vie");
    textprintf_ex(buffer, font, 120, 415, text_color, -1, "- Chaque mission est limitee en temps");
    textprintf_ex(buffer, font, 120, 440, text_color, -1, "- Les boss apparaissent uniquement aux niveaux 5, 10 et 15");
    textprintf_ex(buffer, font, 120, 465, text_color, -1, "- Le classement garde les meilleurs scores localement");
    textprintf_centre_ex(buffer, font, SCREEN_WIDTH / 2, 515, text_color, -1,
                         "Entree ou Echap pour revenir au menu");
}
