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
    PROJECTILE_HEIGHT = 14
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

void run_game(void)
{
    BITMAP *buffer;
    BITMAP *background;
    BITMAP *ship;
    Star stars[STAR_COUNT];
    Projectile projectiles[MAX_PROJECTILES];
    int ship_x;
    int ship_y;
    int ship_width;
    int previous_space_state;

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
    ship_x = (SCREEN_WIDTH - ship_width) / 2;
    ship_y = SCREEN_HEIGHT - 90;
    previous_space_state = 0;

    init_stars(stars);
    init_projectiles(projectiles);

    while (!key[KEY_ESC])
    {
        if (key[KEY_LEFT])
        {
            ship_x -= SHIP_SPEED;
        }
        if (key[KEY_RIGHT])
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

        if (key[KEY_SPACE] && !previous_space_state)
        {
            fire_projectile(projectiles, ship_x, ship_width, ship_y);
        }
        previous_space_state = key[KEY_SPACE];

        update_stars(stars);
        update_projectiles(projectiles);
        draw_background(buffer, stars, background);
        draw_projectiles(buffer, projectiles);
        draw_ship(buffer, ship, ship_x, ship_y);
        textprintf_ex(buffer, font, 10, 10, makecol(255, 255, 255), -1,
                      "Gauche/droite pour bouger - Espace pour tirer - Echap pour quitter");
        blit(buffer, screen, 0, 0, 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT);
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