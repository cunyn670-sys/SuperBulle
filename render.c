#include <stdlib.h>
#include "render.h"

void init_stars(Star stars[STAR_COUNT])
{
    int i;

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

void draw_ship(BITMAP *buffer, BITMAP *ship, const Player *player)
{
    if (ship != NULL)
    {
        draw_sprite(buffer, ship, player->x, player->y);
        return;
    }

    rectfill(buffer, player->x + 18, player->y + 8, player->x + 42, player->y + 30, makecol(220, 220, 230));
    rectfill(buffer, player->x + 26, player->y, player->x + 34, player->y + 38, makecol(190, 190, 210));
    triangle(buffer, player->x, player->y + 12, player->x + 24, player->y + 20, player->x, player->y + 28, makecol(210, 210, 220));
    triangle(buffer, player->x + 60, player->y + 12, player->x + 36, player->y + 20, player->x + 60, player->y + 28, makecol(210, 210, 220));
    line(buffer, player->x + 8, player->y + 14, player->x + 18, player->y + 10, makecol(255, 70, 70));
    line(buffer, player->x + 52, player->y + 10, player->x + 42, player->y + 14, makecol(255, 70, 70));
}

void draw_projectiles(BITMAP *buffer, const Projectile projectiles[MAX_PROJECTILES])
{
    int i;

    for (i = 0; i < MAX_PROJECTILES; ++i)
    {
        if (projectiles[i].active)
        {
            rectfill(buffer,
                     projectiles[i].x,
                     projectiles[i].y,
                     projectiles[i].x + PROJECTILE_WIDTH,
                     projectiles[i].y + PROJECTILE_HEIGHT,
                     makecol(255, 80, 80));
            rectfill(buffer,
                     projectiles[i].x + 1,
                     projectiles[i].y + 2,
                     projectiles[i].x + PROJECTILE_WIDTH - 1,
                     projectiles[i].y + PROJECTILE_HEIGHT,
                     makecol(255, 220, 120));
        }
    }
}

static void draw_bubble(BITMAP *buffer, int bubble_x, int bubble_y, int bubble_width)
{
    int radius;

    radius = bubble_width / 2;
    circlefill(buffer, bubble_x + radius, bubble_y + radius, radius, makecol(90, 200, 255));
    circle(buffer, bubble_x + radius, bubble_y + radius, radius, makecol(220, 250, 255));
    circlefill(buffer, bubble_x + radius - radius / 3, bubble_y + radius - radius / 3, radius / 4, makecol(255, 255, 255));
}

void draw_bubbles(BITMAP *buffer, const Bubble bubbles[MAX_BUBBLES])
{
    int i;

    for (i = 0; i < MAX_BUBBLES; ++i)
    {
        if (bubbles[i].active)
        {
            draw_bubble(buffer, bubbles[i].x, bubbles[i].y, bubbles[i].width);
        }
    }
}

void draw_menu(BITMAP *buffer, const Star stars[STAR_COUNT], int selected_option, int can_continue,
               int current_level, int unlocked_level_count)
{
    int title_color;
    int normal_color;
    int selected_color;
    int disabled_color;

    title_color = makecol(255, 230, 120);
    normal_color = makecol(220, 220, 220);
    selected_color = makecol(120, 255, 180);
    disabled_color = makecol(120, 120, 120);

    draw_background(buffer, stars, NULL);
    textprintf_centre_ex(buffer, font, SCREEN_WIDTH / 2, 120, title_color, -1, "SUPER-BULLE");
    textprintf_centre_ex(buffer, font, SCREEN_WIDTH / 2, 180, normal_color, -1, "Choisis une option avec haut/bas");
    textprintf_centre_ex(buffer, font, SCREEN_WIDTH / 2, 220,
                         selected_option == 0 ? selected_color : normal_color, -1, "Nouvelle partie");
    textprintf_centre_ex(buffer, font, SCREEN_WIDTH / 2, 250,
                         selected_option == 1 ? selected_color : (can_continue ? normal_color : disabled_color), -1,
                         "Continuer");
    textprintf_centre_ex(buffer, font, SCREEN_WIDTH / 2, 280,
                         selected_option == 2 ? selected_color : normal_color, -1, "Changer de niveau");
    textprintf_centre_ex(buffer, font, SCREEN_WIDTH / 2, 310,
                         selected_option == 3 ? selected_color : normal_color, -1, "Regles");
    textprintf_centre_ex(buffer, font, SCREEN_WIDTH / 2, 340,
                         selected_option == 4 ? selected_color : normal_color, -1, "Quitter");
    textprintf_centre_ex(buffer, font, SCREEN_WIDTH / 2, 390, normal_color, -1,
                         "Niveau actuel : %d / %d", current_level + 1, TOTAL_LEVELS);
    textprintf_centre_ex(buffer, font, SCREEN_WIDTH / 2, 415, normal_color, -1,
                         "Niveaux debloques : %d", unlocked_level_count);
    textprintf_centre_ex(buffer, font, SCREEN_WIDTH / 2, 455, normal_color, -1,
                         "Dans le jeu : Q/D pour bouger, espace pour tirer");
    textprintf_centre_ex(buffer, font, SCREEN_WIDTH / 2, 480, normal_color, -1,
                         "Entree pour valider");
}

void draw_level_select(BITMAP *buffer, const Star stars[STAR_COUNT], int selected_level, int unlocked_level_count)
{
    int i;
    int color;

    draw_background(buffer, stars, NULL);
    textprintf_centre_ex(buffer, font, SCREEN_WIDTH / 2, 110, makecol(255, 230, 120), -1, "CHOIX DU NIVEAU");
    textprintf_centre_ex(buffer, font, SCREEN_WIDTH / 2, 150, makecol(220, 220, 220), -1,
                         "Seuls les niveaux gagnes sont debloques ensuite");

    for (i = 0; i < TOTAL_LEVELS; ++i)
    {
        if (i == selected_level)
        {
            color = makecol(120, 255, 180);
        }
        else if (i < unlocked_level_count)
        {
            color = makecol(220, 220, 220);
        }
        else
        {
            color = makecol(120, 120, 120);
        }

        if (i < unlocked_level_count)
        {
            textprintf_centre_ex(buffer, font, SCREEN_WIDTH / 2, 220 + i * 32, color, -1,
                                 "Niveau %d", i + 1);
        }
        else
        {
            textprintf_centre_ex(buffer, font, SCREEN_WIDTH / 2, 220 + i * 32, color, -1,
                                 "Niveau %d - verrouille", i + 1);
        }
    }

    textprintf_centre_ex(buffer, font, SCREEN_WIDTH / 2, 430, makecol(220, 220, 220), -1,
                         "Entree pour lancer - Echap pour revenir");
}

void draw_rules(BITMAP *buffer, const Star stars[STAR_COUNT])
{
    int text_color;

    text_color = makecol(220, 220, 220);
    draw_background(buffer, stars, NULL);
    textprintf_centre_ex(buffer, font, SCREEN_WIDTH / 2, 110, makecol(255, 230, 120), -1, "REGLES");
    textprintf_ex(buffer, font, 120, 180, text_color, -1, "- Deplace le vaisseau avec Q et D");
    textprintf_ex(buffer, font, 120, 210, text_color, -1, "- Appuie sur espace pour tirer");
    textprintf_ex(buffer, font, 120, 240, text_color, -1, "- Une bulle touchee se divise en deux plus petites");
    textprintf_ex(buffer, font, 120, 270, text_color, -1, "- Si une bulle touche le joueur, la partie est perdue");
    textprintf_ex(buffer, font, 120, 300, text_color, -1, "- Apres 2 divisions, une bulle touchee disparait");
    textprintf_ex(buffer, font, 120, 330, text_color, -1, "- Apres 3 rebonds au sol, une bulle disparait sans rapporter de points");
    textprintf_ex(buffer, font, 120, 360, text_color, -1, "- S'il n'y a plus de bulles, une nouvelle vague apparait");
    textprintf_ex(buffer, font, 120, 390, text_color, -1, "- Atteins le score objectif avant de gagner le niveau");
    textprintf_centre_ex(buffer, font, SCREEN_WIDTH / 2, 440, text_color, -1,
                         "Entree ou Echap pour revenir au menu");
}
