#include <allegro.h>
#include <stdlib.h>
#include <time.h>
#include "game.h"

enum
{
    SCREEN_WIDTH = 800,
    SCREEN_HEIGHT = 600,
    SHIP_SPEED = 6,
    STAR_COUNT = 70,
    MAX_PROJECTILES = 12,
    PROJECTILE_SPEED = 10,
    PROJECTILE_WIDTH = 4,
    PROJECTILE_HEIGHT = 14,
    MAX_ENEMIES = 4,
    ENEMY_BASE_SPEED = 1,
    GRAVITY = 1,
    BOUNCE_SPEED = -13,
    MENU_PLAY = 0,
    MENU_RULES = 1,
    MENU_QUIT = 2
};

typedef struct
{
    int x;
    int y;
    int speed;
    int color;
} Star;

typedef struct
{
    int x;
    int y;
    int active;
} Projectile;

typedef struct
{
    int x;
    int y;
    int width;
    int height;
    int dx;
    int dy;
    int bounce_count;
    int active;
} Enemy;

typedef enum
{
    STATE_MENU,
    STATE_RULES,
    STATE_PLAYING
} GameState;

static void initialisation_allegro(void)
{
    allegro_init();
    install_keyboard();
    install_timer();

    set_color_depth(desktop_color_depth());
    if (set_gfx_mode(GFX_AUTODETECT_WINDOWED, SCREEN_WIDTH, SCREEN_HEIGHT, 0, 0) != 0)
    {
        allegro_message("Probleme mode graphique");
        allegro_exit();
        exit(EXIT_FAILURE);
    }
}

static void init_stars(Star stars[STAR_COUNT])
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

static void update_stars(Star stars[STAR_COUNT])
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

static void draw_background(BITMAP *buffer, const Star stars[STAR_COUNT], BITMAP *background)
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

static void draw_ship(BITMAP *buffer, BITMAP *ship, int ship_x, int ship_y)
{
    if (ship != NULL)
    {
        draw_sprite(buffer, ship, ship_x, ship_y);
        return;
    }

    rectfill(buffer, ship_x + 18, ship_y + 8, ship_x + 42, ship_y + 30, makecol(220, 220, 230));
    rectfill(buffer, ship_x + 26, ship_y, ship_x + 34, ship_y + 38, makecol(190, 190, 210));
    triangle(buffer, ship_x, ship_y + 12, ship_x + 24, ship_y + 20, ship_x, ship_y + 28, makecol(210, 210, 220));
    triangle(buffer, ship_x + 60, ship_y + 12, ship_x + 36, ship_y + 20, ship_x + 60, ship_y + 28, makecol(210, 210, 220));
    line(buffer, ship_x + 8, ship_y + 14, ship_x + 18, ship_y + 10, makecol(255, 70, 70));
    line(buffer, ship_x + 52, ship_y + 10, ship_x + 42, ship_y + 14, makecol(255, 70, 70));
}

static void init_projectiles(Projectile projectiles[MAX_PROJECTILES])
{
    int i;

    for (i = 0; i < MAX_PROJECTILES; ++i)
    {
        projectiles[i].active = 0;
        projectiles[i].x = 0;
        projectiles[i].y = 0;
    }
}

static void init_enemies(Enemy enemies[MAX_ENEMIES])
{
    int i;

    for (i = 0; i < MAX_ENEMIES; ++i)
    {
        enemies[i].width = 34 + rand() % 22;
        enemies[i].height = enemies[i].width;
        enemies[i].x = 120 + i * 140;
        enemies[i].y = 70 + (i % 2) * 50;
        enemies[i].dx = (rand() % 2 == 0) ? ENEMY_BASE_SPEED : -ENEMY_BASE_SPEED;
        enemies[i].dy = 1 + rand() % 2;
        enemies[i].bounce_count = 0;
        enemies[i].active = 1;
    }
}

static void fire_projectile(Projectile projectiles[MAX_PROJECTILES], int ship_x, int ship_width, int ship_y)
{
    int i;

    for (i = 0; i < MAX_PROJECTILES; ++i)
    {
        if (!projectiles[i].active)
        {
            projectiles[i].active = 1;
            projectiles[i].x = ship_x + ship_width / 2 - PROJECTILE_WIDTH / 2;
            projectiles[i].y = ship_y - PROJECTILE_HEIGHT;
            return;
        }
    }
}

static void update_projectiles(Projectile projectiles[MAX_PROJECTILES])
{
    int i;

    for (i = 0; i < MAX_PROJECTILES; ++i)
    {
        if (projectiles[i].active)
        {
            projectiles[i].y -= PROJECTILE_SPEED;
            if (projectiles[i].y + PROJECTILE_HEIGHT < 0)
            {
                projectiles[i].active = 0;
            }
        }
    }
}

static void update_enemies(Enemy enemies[MAX_ENEMIES])
{
    int i;
    int max_x;
    int max_y;

    for (i = 0; i < MAX_ENEMIES; ++i)
    {
        if (!enemies[i].active)
        {
            continue;
        }

        max_x = SCREEN_WIDTH - enemies[i].width;
        max_y = SCREEN_HEIGHT - enemies[i].height;

        enemies[i].x += enemies[i].dx;
        enemies[i].y += enemies[i].dy;
        enemies[i].dy += GRAVITY;

        if (enemies[i].x <= 0)
        {
            enemies[i].x = 0;
            enemies[i].dx = 1 + rand() % 2;
        }
        else if (enemies[i].x >= max_x)
        {
            enemies[i].x = max_x;
            enemies[i].dx = -(1 + rand() % 2);
        }

        if (enemies[i].y >= max_y)
        {
            enemies[i].y = max_y;
            enemies[i].bounce_count++;
            if (enemies[i].bounce_count >= 3)
            {
                enemies[i].active = 0;
                continue;
            }
            enemies[i].dy = BOUNCE_SPEED - (rand() % 3);
        }

        if (enemies[i].y <= 0)
        {
            enemies[i].y = 0;
            if (enemies[i].dy < 0)
            {
                enemies[i].dy = -enemies[i].dy;
            }
        }

        if (rand() % 80 == 0)
        {
            enemies[i].dx = (rand() % 5) - 2;
            if (enemies[i].dx == 0)
            {
                enemies[i].dx = (rand() % 2 == 0) ? ENEMY_BASE_SPEED : -ENEMY_BASE_SPEED;
            }
        }
    }
}

static void draw_projectiles(BITMAP *buffer, const Projectile projectiles[MAX_PROJECTILES])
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

static void draw_enemy(BITMAP *buffer, int enemy_x, int enemy_y, int enemy_width, int enemy_height)
{
    int radius;

    radius = enemy_width / 2;
    circlefill(buffer, enemy_x + radius, enemy_y + radius, radius, makecol(90, 200, 255));
    circle(buffer, enemy_x + radius, enemy_y + radius, radius, makecol(220, 250, 255));
    circlefill(buffer, enemy_x + radius - radius / 3, enemy_y + radius - radius / 3, radius / 4, makecol(255, 255, 255));
}

static void draw_enemies(BITMAP *buffer, const Enemy enemies[MAX_ENEMIES])
{
    int i;

    for (i = 0; i < MAX_ENEMIES; ++i)
    {
        if (enemies[i].active)
        {
            draw_enemy(buffer, enemies[i].x, enemies[i].y, enemies[i].width, enemies[i].height);
        }
    }
}

static int rectangles_overlap(int x1, int y1, int w1, int h1, int x2, int y2, int w2, int h2)
{
    return x1 < x2 + w2 && x1 + w1 > x2 && y1 < y2 + h2 && y1 + h1 > y2;
}

static void handle_projectile_enemy_collisions(Projectile projectiles[MAX_PROJECTILES], Enemy enemies[MAX_ENEMIES])
{
    int i;
    int j;

    for (i = 0; i < MAX_PROJECTILES; ++i)
    {
        if (!projectiles[i].active)
        {
            continue;
        }

        for (j = 0; j < MAX_ENEMIES; ++j)
        {
            if (!enemies[j].active)
            {
                continue;
            }

            if (rectangles_overlap(projectiles[i].x, projectiles[i].y, PROJECTILE_WIDTH, PROJECTILE_HEIGHT,
                                   enemies[j].x, enemies[j].y, enemies[j].width, enemies[j].height))
            {
                projectiles[i].active = 0;
                enemies[j].active = 0;
                break;
            }
        }
    }
}

static int player_hit_by_enemy(int ship_x, int ship_y, int ship_width, int ship_height, const Enemy enemies[MAX_ENEMIES])
{
    int i;

    for (i = 0; i < MAX_ENEMIES; ++i)
    {
        if (!enemies[i].active)
        {
            continue;
        }

        if (rectangles_overlap(ship_x, ship_y, ship_width, ship_height,
                               enemies[i].x, enemies[i].y, enemies[i].width, enemies[i].height))
        {
            return 1;
        }
    }

    return 0;
}

static int count_active_enemies(const Enemy enemies[MAX_ENEMIES])
{
    int i;
    int count;

    count = 0;
    for (i = 0; i < MAX_ENEMIES; ++i)
    {
        if (enemies[i].active)
        {
            count++;
        }
    }

    return count;
}

static void reset_game(Projectile projectiles[MAX_PROJECTILES], Enemy enemies[MAX_ENEMIES],
                       int *ship_x, int *ship_y, int ship_width,
                       int *previous_space_state, int *game_over, int *game_won)
{
    *ship_x = (SCREEN_WIDTH - ship_width) / 2;
    *ship_y = SCREEN_HEIGHT - 90;
    *previous_space_state = 0;
    *game_over = 0;
    *game_won = 0;
    init_projectiles(projectiles);
    init_enemies(enemies);
}

static void draw_menu(BITMAP *buffer, const Star stars[STAR_COUNT], int selected_option)
{
    int title_color;
    int normal_color;
    int selected_color;

    title_color = makecol(255, 230, 120);
    normal_color = makecol(220, 220, 220);
    selected_color = makecol(120, 255, 180);

    draw_background(buffer, stars, NULL);
    textprintf_centre_ex(buffer, font, SCREEN_WIDTH / 2, 120, title_color, -1, "SUPER-BULLE");
    textprintf_centre_ex(buffer, font, SCREEN_WIDTH / 2, 180, normal_color, -1, "Choisis une option avec haut/bas");
    textprintf_centre_ex(buffer, font, SCREEN_WIDTH / 2, 220,
                         selected_option == MENU_PLAY ? selected_color : normal_color, -1, "Jouer");
    textprintf_centre_ex(buffer, font, SCREEN_WIDTH / 2, 250,
                         selected_option == MENU_RULES ? selected_color : normal_color, -1, "Regles");
    textprintf_centre_ex(buffer, font, SCREEN_WIDTH / 2, 280,
                         selected_option == MENU_QUIT ? selected_color : normal_color, -1, "Quitter");
    textprintf_centre_ex(buffer, font, SCREEN_WIDTH / 2, 340, normal_color, -1,
                         "Dans le jeu : gauche/droite pour bouger, espace pour tirer");
    textprintf_centre_ex(buffer, font, SCREEN_WIDTH / 2, 370, normal_color, -1,
                         "Entree pour valider");
}

static void draw_rules(BITMAP *buffer, const Star stars[STAR_COUNT])
{
    int text_color;

    text_color = makecol(220, 220, 220);
    draw_background(buffer, stars, NULL);
    textprintf_centre_ex(buffer, font, SCREEN_WIDTH / 2, 110, makecol(255, 230, 120), -1, "REGLES");
    textprintf_ex(buffer, font, 120, 180, text_color, -1, "- Deplace le vaisseau avec les fleches gauche/droite");
    textprintf_ex(buffer, font, 120, 210, text_color, -1, "- Appuie sur espace pour tirer");
    textprintf_ex(buffer, font, 120, 240, text_color, -1, "- Les projectiles detruisent les bulles");
    textprintf_ex(buffer, font, 120, 270, text_color, -1, "- Si une bulle touche le joueur, la partie est perdue");
    textprintf_ex(buffer, font, 120, 300, text_color, -1, "- Chaque bulle disparait apres 3 rebonds au sol");
    textprintf_centre_ex(buffer, font, SCREEN_WIDTH / 2, 380, text_color, -1,
                         "Entree ou Echap pour revenir au menu");
}

void run_game(void)
{
    BITMAP *buffer;
    BITMAP *background;
    BITMAP *ship;
    Star stars[STAR_COUNT];
    Projectile projectiles[MAX_PROJECTILES];
    Enemy enemies[MAX_ENEMIES];
    int ship_x;
    int ship_y;
    int ship_width;
    int ship_height;
    int menu_selection;
    int previous_space_state;
    int previous_up_state;
    int previous_down_state;
    int previous_enter_state;
    int game_over;
    int game_won;
    int done;
    GameState state;

    srand((unsigned int) time(NULL));
    initialisation_allegro();

    buffer = create_bitmap(SCREEN_WIDTH, SCREEN_HEIGHT);
    background = load_bitmap("fond.bmp", NULL);
    ship = load_bitmap("vaisseau.bmp", NULL);

    if (buffer == NULL)
    {
        allegro_message("Impossible de creer le buffer");
        allegro_exit();
        exit(EXIT_FAILURE);
    }

    ship_width = ship != NULL ? ship->w : 60;
    ship_height = ship != NULL ? ship->h : 38;
    ship_x = (SCREEN_WIDTH - ship_width) / 2;
    ship_y = SCREEN_HEIGHT - 90;
    menu_selection = MENU_PLAY;
    previous_space_state = 0;
    previous_up_state = 0;
    previous_down_state = 0;
    previous_enter_state = 0;
    game_over = 0;
    game_won = 0;
    done = 0;
    state = STATE_MENU;

    init_stars(stars);
    init_projectiles(projectiles);
    init_enemies(enemies);

    while (!done)
    {
        if (state == STATE_MENU)
        {
            if (key[KEY_UP] && !previous_up_state)
            {
                menu_selection--;
                if (menu_selection < MENU_PLAY)
                {
                    menu_selection = MENU_QUIT;
                }
            }
            if (key[KEY_DOWN] && !previous_down_state)
            {
                menu_selection++;
                if (menu_selection > MENU_QUIT)
                {
                    menu_selection = MENU_PLAY;
                }
            }
            if (key[KEY_ENTER] && !previous_enter_state)
            {
                if (menu_selection == MENU_PLAY)
                {
                    reset_game(projectiles, enemies, &ship_x, &ship_y, ship_width,
                               &previous_space_state, &game_over, &game_won);
                    state = STATE_PLAYING;
                }
                else if (menu_selection == MENU_RULES)
                {
                    state = STATE_RULES;
                }
                else
                {
                    done = 1;
                }
            }
        }
        else if (state == STATE_RULES)
        {
            if ((key[KEY_ENTER] && !previous_enter_state) || key[KEY_ESC])
            {
                state = STATE_MENU;
            }
        }
        else if (state == STATE_PLAYING)
        {
            if (key[KEY_ESC])
            {
                state = STATE_MENU;
                previous_space_state = 0;
            }
            else
            {
                if (!game_over && !game_won && key[KEY_LEFT])
                {
                    ship_x -= SHIP_SPEED;
                }
                if (!game_over && !game_won && key[KEY_RIGHT])
                {
                    ship_x += SHIP_SPEED;
                }

                if (ship_x < 0)
                {
                    ship_x = 0;
                }
                if (ship_x > SCREEN_WIDTH - ship_width)
                {
                    ship_x = SCREEN_WIDTH - ship_width;
                }

                if (!game_over && !game_won && key[KEY_SPACE] && !previous_space_state)
                {
                    fire_projectile(projectiles, ship_x, ship_width, ship_y);
                }
                previous_space_state = key[KEY_SPACE];

                update_stars(stars);
                if (!game_over && !game_won)
                {
                    update_projectiles(projectiles);
                    update_enemies(enemies);
                    handle_projectile_enemy_collisions(projectiles, enemies);

                    if (player_hit_by_enemy(ship_x, ship_y, ship_width, ship_height, enemies))
                    {
                        game_over = 1;
                    }

                    if (count_active_enemies(enemies) == 0)
                    {
                        game_won = 1;
                    }
                }

                draw_background(buffer, stars, background);
                draw_enemies(buffer, enemies);
                draw_projectiles(buffer, projectiles);
                draw_ship(buffer, ship, ship_x, ship_y);
                textprintf_ex(buffer, font, 10, 10, makecol(255, 255, 255), -1,
                              "Gauche/droite pour bouger - Espace pour tirer - Echap pour menu");
                textprintf_ex(buffer, font, 10, 28, makecol(255, 255, 255), -1,
                              "Bulles restantes : %d", count_active_enemies(enemies));
                if (game_over)
                {
                    textprintf_centre_ex(buffer, font, SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2,
                                         makecol(255, 80, 80), -1, "Partie terminee");
                    textprintf_centre_ex(buffer, font, SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 + 18,
                                         makecol(255, 255, 255), -1, "Une bulle t'a touche");
                    textprintf_centre_ex(buffer, font, SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 + 36,
                                         makecol(255, 255, 255), -1, "Entree pour revenir au menu");
                }
                if (game_won)
                {
                    textprintf_centre_ex(buffer, font, SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2,
                                         makecol(120, 255, 180), -1, "Victoire");
                    textprintf_centre_ex(buffer, font, SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 + 18,
                                         makecol(255, 255, 255), -1, "Toutes les bulles ont disparu");
                    textprintf_centre_ex(buffer, font, SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 + 36,
                                         makecol(255, 255, 255), -1, "Entree pour revenir au menu");
                }

                if ((game_over || game_won) && key[KEY_ENTER] && !previous_enter_state)
                {
                    state = STATE_MENU;
                }
            }
        }

        if (state == STATE_MENU)
        {
            update_stars(stars);
            draw_menu(buffer, stars, menu_selection);
        }
        else if (state == STATE_RULES)
        {
            update_stars(stars);
            draw_rules(buffer, stars);
        }

        blit(buffer, screen, 0, 0, 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT);
        previous_up_state = key[KEY_UP];
        previous_down_state = key[KEY_DOWN];
        previous_enter_state = key[KEY_ENTER];
        rest(16);
    }

    if (ship != NULL)
    {
        destroy_bitmap(ship);
    }
    if (background != NULL)
    {
        destroy_bitmap(background);
    }
    destroy_bitmap(buffer);
    allegro_exit();
}
