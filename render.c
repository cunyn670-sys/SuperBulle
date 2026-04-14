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

void draw_ship(BITMAP *buffer, BITMAP *ship, const Player *player)
{
    int center_x;
    int center_y;

    /* Le vaisseau est dessine directement pour eviter les problemes de sprite. */
    (void) ship;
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

void draw_projectiles(BITMAP *buffer, const Projectile projectiles[MAX_PROJECTILES])
{
    int i;

    /* Dessine tous les tirs actuellement actifs. */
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

void draw_bubbles(BITMAP *buffer, const Bubble bubbles[MAX_BUBBLES])
{
    int i;

    /* Parcourt toutes les bulles visibles et les affiche. */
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

    /* Les niveaux verrouilles sont affiches en grise pour guider le joueur. */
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

    /* Resume rapide des commandes et des regles du jeu. */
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
