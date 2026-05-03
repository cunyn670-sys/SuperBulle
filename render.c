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
                  BITMAP *planet_assets[PLANET_ASSET_COUNT])
{
    int i;
    int style_index;
    BITMAP *planet_sprite;

    /* Parcourt toutes les bulles visibles et les affiche. */
    for (i = 0; i < MAX_BUBBLES; ++i)
    {
        if (bubbles[i].active)
        {
            style_index = (bubbles[i].x / 7 + bubbles[i].y / 11 + bubbles[i].width * 3) % PLANET_ASSET_COUNT;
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

    /* Ecran principal : options, niveau courant et progression globale. */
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
                         "Chapitre %d - niveau %d / %d",
                         get_level_chapter(current_level), get_level_number_in_chapter(current_level), TOTAL_LEVELS);
    textprintf_centre_ex(buffer, font, SCREEN_WIDTH / 2, 415, normal_color, -1,
                         "Niveaux debloques : %d", unlocked_level_count);
    textprintf_centre_ex(buffer, font, SCREEN_WIDTH / 2, 455, normal_color, -1,
                         "Q/D pour bouger, espace pour tirer, capsules jaunes = tir large");
    textprintf_centre_ex(buffer, font, SCREEN_WIDTH / 2, 480, normal_color, -1,
                         "Entree pour valider");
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
    textprintf_centre_ex(buffer, font, SCREEN_WIDTH / 2, 110, makecol(255, 230, 120), -1, "CHOIX DU NIVEAU");
    textprintf_centre_ex(buffer, font, SCREEN_WIDTH / 2, 150, makecol(220, 220, 220), -1,
                         "Seuls les niveaux gagnes sont debloques ensuite");

    for (chapter = 0; chapter < TOTAL_CHAPTERS; ++chapter)
    {
        x = 150 + chapter * 250;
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
                                     "Niveau %d", level + 1);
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
    textprintf_ex(buffer, font, 120, 165, text_color, -1, "- Deplace le vaisseau avec Q et D");
    textprintf_ex(buffer, font, 120, 190, text_color, -1, "- Appuie sur espace pour tirer");
    textprintf_ex(buffer, font, 120, 215, text_color, -1, "- Ramasse une capsule jaune au sol pour activer le tir large");
    textprintf_ex(buffer, font, 120, 240, text_color, -1, "- Le tir large dure 5 secondes et utilise une barre de temps");
    textprintf_ex(buffer, font, 120, 265, text_color, -1, "- Une bulle touchee se divise en deux plus petites");
    textprintf_ex(buffer, font, 120, 290, text_color, -1, "- Si une bulle touche le joueur, la partie est perdue");
    textprintf_ex(buffer, font, 120, 315, text_color, -1, "- Apres 2 divisions, une bulle touchee disparait");
    textprintf_ex(buffer, font, 120, 340, text_color, -1, "- Apres 3 rebonds au sol, une bulle disparait sans rapporter de points");
    textprintf_ex(buffer, font, 120, 365, text_color, -1, "- S'il n'y a plus de bulles, une nouvelle vague apparait");
    textprintf_ex(buffer, font, 120, 390, text_color, -1, "- Atteins le score objectif avant de gagner le niveau");
    textprintf_centre_ex(buffer, font, SCREEN_WIDTH / 2, 440, text_color, -1,
                         "Entree ou Echap pour revenir au menu");
}
