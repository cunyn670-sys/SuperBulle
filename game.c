#include <allegro.h>
#include <stdlib.h>
#include <time.h>
#include "game.h"
#include "config.h"
#include "render.h"
#include "player.h"
#include "projectile.h"
#include "bubble.h"
#include "collision.h"
#include "level.h"

typedef enum
{
    STATE_MENU,
    STATE_LEVEL_SELECT,
    STATE_RULES,
    STATE_PLAYING
} GameState;

typedef enum
{
    MENU_NEW_GAME,
    MENU_CONTINUE,
    MENU_CHANGE_LEVEL,
    MENU_RULES,
    MENU_QUIT,
    MENU_COUNT
} MenuOption;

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

static void reset_game(Projectile projectiles[MAX_PROJECTILES], Bubble bubbles[MAX_BUBBLES],
                       Player *player, const LevelConfig *level_config,
                       int *previous_space_state, int *game_over, int *game_won,
                       int *score, int *elapsed_frames)
{
    init_player(player, player->width, player->height);
    *previous_space_state = 0;
    *game_over = 0;
    *game_won = 0;
    *score = 0;
    *elapsed_frames = 0;
    init_projectiles(projectiles);
    init_bubbles(bubbles, level_config);
}

void run_game(void)
{
    BITMAP *buffer;
    BITMAP *background;
    BITMAP *ship;
    Star stars[STAR_COUNT];
    Projectile projectiles[MAX_PROJECTILES];
    Bubble bubbles[MAX_BUBBLES];
    Player player;
    int menu_selection;
    int previous_space_state;
    int previous_up_state;
    int previous_down_state;
    int previous_enter_state;
    int game_over;
    int game_won;
    int done;
    int selected_level;
    int unlocked_level_count;
    int has_saved_game;
    int score;
    int elapsed_frames;
    GameState state;
    const LevelConfig *current_level_config;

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

    init_player(&player, ship != NULL ? ship->w : 60, ship != NULL ? ship->h : 38);
    menu_selection = MENU_NEW_GAME;
    previous_space_state = 0;
    previous_up_state = 0;
    previous_down_state = 0;
    previous_enter_state = 0;
    game_over = 0;
    game_won = 0;
    done = 0;
    selected_level = 0;
    unlocked_level_count = 1;
    has_saved_game = 0;
    score = 0;
    elapsed_frames = 0;
    state = STATE_MENU;
    current_level_config = get_level_config(selected_level);

    init_stars(stars);
    init_projectiles(projectiles);
    init_bubbles(bubbles, current_level_config);

    while (!done)
    {
        if (state == STATE_MENU)
        {
            if (key[KEY_UP] && !previous_up_state)
            {
                menu_selection--;
                if (menu_selection < 0)
                {
                    menu_selection = MENU_COUNT - 1;
                }
            }
            if (key[KEY_DOWN] && !previous_down_state)
            {
                menu_selection++;
                if (menu_selection >= MENU_COUNT)
                {
                    menu_selection = 0;
                }
            }
            if (key[KEY_ENTER] && !previous_enter_state)
            {
                if (menu_selection == MENU_NEW_GAME)
                {
                    current_level_config = get_level_config(selected_level);
                    reset_game(projectiles, bubbles, &player, current_level_config,
                               &previous_space_state, &game_over, &game_won, &score, &elapsed_frames);
                    has_saved_game = 1;
                    state = STATE_PLAYING;
                }
                else if (menu_selection == MENU_CONTINUE)
                {
                    if (has_saved_game && !game_over && !game_won)
                    {
                        state = STATE_PLAYING;
                    }
                }
                else if (menu_selection == MENU_CHANGE_LEVEL)
                {
                    state = STATE_LEVEL_SELECT;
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
        else if (state == STATE_LEVEL_SELECT)
        {
            if (key[KEY_UP] && !previous_up_state)
            {
                selected_level--;
                if (selected_level < 0)
                {
                    selected_level = get_level_count() - 1;
                }
            }
            if (key[KEY_DOWN] && !previous_down_state)
            {
                selected_level++;
                if (selected_level >= get_level_count())
                {
                    selected_level = 0;
                }
            }
            if ((key[KEY_ENTER] && !previous_enter_state) && selected_level < unlocked_level_count)
            {
                current_level_config = get_level_config(selected_level);
                reset_game(projectiles, bubbles, &player, current_level_config,
                           &previous_space_state, &game_over, &game_won, &score, &elapsed_frames);
                has_saved_game = 1;
                state = STATE_PLAYING;
            }
            if (key[KEY_ESC])
            {
                state = STATE_MENU;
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
                current_level_config = get_level_config(selected_level);

                if (!game_over && !game_won && key[KEY_Q])
                {
                    move_player_left(&player);
                }
                if (!game_over && !game_won && key[KEY_D])
                {
                    move_player_right(&player);
                }
                clamp_player(&player);

                if (!game_over && !game_won && key[KEY_SPACE] && !previous_space_state)
                {
                    fire_projectile(projectiles, player.x, player.width, player.y);
                }
                previous_space_state = key[KEY_SPACE];

                update_stars(stars);
                if (!game_over && !game_won)
                {
                    elapsed_frames++;
                    update_projectiles(projectiles);
                    update_bubbles(bubbles, current_level_config);
                    score += handle_projectile_bubble_collisions(projectiles, bubbles, current_level_config);

                    if (player_hit_by_bubble(&player, bubbles))
                    {
                        game_over = 1;
                        has_saved_game = 0;
                    }

                    if (score >= current_level_config->target_score)
                    {
                        game_won = 1;
                        has_saved_game = 0;
                        if (selected_level + 1 < get_level_count() && unlocked_level_count < selected_level + 2)
                        {
                            unlocked_level_count = selected_level + 2;
                        }
                    }
                    else if (count_active_bubbles(bubbles) == 0)
                    {
                        init_bubbles(bubbles, current_level_config);
                    }
                }

                draw_background(buffer, stars, background);
                draw_bubbles(buffer, bubbles);
                draw_projectiles(buffer, projectiles);
                draw_ship(buffer, ship, &player);
                textprintf_ex(buffer, font, 10, 10, makecol(255, 255, 255), -1,
                              "Q/D pour bouger - Espace pour tirer - Echap pour menu");
                textprintf_ex(buffer, font, 10, 28, makecol(255, 255, 255), -1,
                              "Niveau : %d / %d", selected_level + 1, TOTAL_LEVELS);
                textprintf_ex(buffer, font, 10, 46, makecol(255, 255, 255), -1,
                              "Score : %d / %d", score, current_level_config->target_score);
                textprintf_ex(buffer, font, 10, 64, makecol(255, 255, 255), -1,
                              "Chrono : %02d:%02d", (elapsed_frames / 60) / 60, (elapsed_frames / 60) % 60);
                textprintf_ex(buffer, font, 10, 82, makecol(255, 255, 255), -1,
                              "Objectif : atteindre %d points", current_level_config->target_score);
                textprintf_ex(buffer, font, 10, 100, makecol(255, 255, 255), -1,
                              "Bulles restantes : %d", count_active_bubbles(bubbles));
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
                                         makecol(255, 255, 255), -1, "Objectif atteint : %d points", score);
                    textprintf_centre_ex(buffer, font, SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 + 36,
                                         makecol(255, 255, 255), -1,
                                         selected_level + 1 < get_level_count()
                                         ? "Le niveau suivant est debloque"
                                         : "Tous les niveaux sont termines");
                    textprintf_centre_ex(buffer, font, SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 + 54,
                                         makecol(255, 255, 255), -1, "Entree pour revenir au menu");
                }

                if ((game_over || game_won) && key[KEY_ENTER] && !previous_enter_state)
                {
                    if (game_won && selected_level + 1 < unlocked_level_count)
                    {
                        selected_level++;
                    }
                    state = STATE_MENU;
                }
            }
        }

        if (state == STATE_MENU)
        {
            update_stars(stars);
            draw_menu(buffer, stars, menu_selection, has_saved_game && !game_over && !game_won,
                      selected_level, unlocked_level_count);
        }
        else if (state == STATE_LEVEL_SELECT)
        {
            update_stars(stars);
            draw_level_select(buffer, stars, selected_level, unlocked_level_count);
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
