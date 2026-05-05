#include <allegro.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#ifdef _WIN32
#ifndef MAX_PATH
#define MAX_PATH 260
#endif
__declspec(dllimport) unsigned long __stdcall GetModuleFileNameA(void *module, char *filename, unsigned long size);
__declspec(dllimport) int __stdcall SetCurrentDirectoryA(const char *path);
#endif
#include "game.h"
#include "config.h"
#include "render.h"
#include "player.h"
#include "projectile.h"
#include "bubble.h"
#include "collision.h"
#include "level.h"
#include "powerup.h"
#include "boss.h"
#include "laser.h"
#include "effects.h"

typedef enum
{
    /* Ecrans principaux du jeu. */
    STATE_MENU,
    STATE_LEVEL_SELECT,
    STATE_RULES,
    STATE_COUNTDOWN,
    STATE_VICTORY,
    STATE_DEFEAT,
    STATE_LEADERBOARD,
    STATE_PLAYING
} GameState;

typedef enum
{
    /* Options affichees dans le menu principal. */
    MENU_NEW_GAME,
    MENU_CONTINUE,
    MENU_CHANGE_LEVEL,
    MENU_LEADERBOARD,
    MENU_COUNT
} MenuOption;

static int apply_display_mode(int fullscreen_enabled)
{
    int mode;

    mode = fullscreen_enabled ? GFX_AUTODETECT_FULLSCREEN : GFX_AUTODETECT_WINDOWED;
    if (set_gfx_mode(mode, SCREEN_WIDTH, SCREEN_HEIGHT, 0, 0) == 0)
    {
        return fullscreen_enabled;
    }

    if (fullscreen_enabled && set_gfx_mode(GFX_AUTODETECT_WINDOWED, SCREEN_WIDTH, SCREEN_HEIGHT, 0, 0) == 0)
    {
        return 0;
    }

    return -1;
}

static void set_working_directory_to_executable(void)
{
#ifdef _WIN32
    char executable_path[MAX_PATH];
    char *last_separator;

    if (GetModuleFileNameA(NULL, executable_path, sizeof(executable_path)) == 0)
    {
        return;
    }

    last_separator = strrchr(executable_path, '\\');
    if (last_separator == NULL)
    {
        return;
    }

    *last_separator = '\0';
    SetCurrentDirectoryA(executable_path);
#endif
}

static int initialisation_allegro(void)
{
    /* Initialise Allegro et ouvre la fenetre de jeu. */
    set_working_directory_to_executable();
    allegro_init();
    install_keyboard();
    install_timer();

    set_color_depth(desktop_color_depth());
    int fullscreen_enabled;

    fullscreen_enabled = apply_display_mode(1);
    if (fullscreen_enabled < 0)
    {
        allegro_message("Probleme mode graphique");
        allegro_exit();
        exit(EXIT_FAILURE);
    }

    return fullscreen_enabled;
}

static BITMAP *load_required_bitmap(const char *path)
{
    BITMAP *bitmap;

    bitmap = load_bitmap(path, NULL);
    if (bitmap == NULL)
    {
        allegro_message("Impossible de charger le fichier BMP :\n%s", path);
        allegro_exit();
        exit(EXIT_FAILURE);
    }

    return bitmap;
}

static void load_level_backgrounds(BITMAP *backgrounds[TOTAL_LEVELS])
{
    int i;
    char filename[64];

    /* Charge exclusivement les fonds BMP du dossier assets. */
    for (i = 0; i < TOTAL_LEVELS; ++i)
    {
        uszprintf(filename, sizeof(filename), "assets/fonds/fond%d.bmp", i + 1);
        backgrounds[i] = load_required_bitmap(filename);
    }
}

static void init_leaderboard(int scores[LEADERBOARD_SIZE], int levels[LEADERBOARD_SIZE])
{
    int i;

    for (i = 0; i < LEADERBOARD_SIZE; ++i)
    {
        scores[i] = 0;
        levels[i] = 0;
    }
}

static void load_leaderboard(int scores[LEADERBOARD_SIZE], int levels[LEADERBOARD_SIZE])
{
    FILE *file;
    int i;
    int score;
    int level;

    init_leaderboard(scores, levels);
    file = fopen("classement.txt", "r");
    if (file == NULL)
    {
        return;
    }

    for (i = 0; i < LEADERBOARD_SIZE; ++i)
    {
        if (fscanf(file, "%d %d", &score, &level) != 2)
        {
            break;
        }
        scores[i] = score;
        levels[i] = level;
    }

    fclose(file);
}

static void save_leaderboard(const int scores[LEADERBOARD_SIZE], const int levels[LEADERBOARD_SIZE])
{
    FILE *file;
    int i;

    file = fopen("classement.txt", "w");
    if (file == NULL)
    {
        return;
    }

    for (i = 0; i < LEADERBOARD_SIZE; ++i)
    {
        fprintf(file, "%d %d\n", scores[i], levels[i]);
    }

    fclose(file);
}

static void register_score(int scores[LEADERBOARD_SIZE], int levels[LEADERBOARD_SIZE],
                           int score, int level_index)
{
    int i;
    int j;

    if (score <= 0)
    {
        return;
    }

    for (i = 0; i < LEADERBOARD_SIZE; ++i)
    {
        if (score > scores[i])
        {
            for (j = LEADERBOARD_SIZE - 1; j > i; --j)
            {
                scores[j] = scores[j - 1];
                levels[j] = levels[j - 1];
            }
            scores[i] = score;
            levels[i] = level_index;
            return;
        }
    }
}

static void reset_combo(int *combo_hits, int *combo_timer, int *combo_message_timer)
{
    *combo_hits = 0;
    *combo_timer = 0;
    *combo_message_timer = 0;
}

static void reset_game(Projectile projectiles[MAX_PROJECTILES], Bubble bubbles[MAX_BUBBLES],
                       BossProjectile boss_projectiles[BOSS_MAX_PROJECTILES],
                       PowerUp *powerup, HeartPickup *heart, Boss *boss, VerticalLaser *laser,
                       Effect effects[MAX_EFFECTS], Player *player,
                       const LevelConfig *level_config,
                       int *previous_space_state, int *game_over, int *game_won,
                       int *time_over, int *score, int *elapsed_frames,
                       PowerUpType *active_powerup_type, int *powerup_frames_left,
                       int *boss_phase_active, int *lives, int *player_invulnerability_frames,
                       int *countdown_frames, int *score_recorded)
{
    /* Remet a zero tout l'etat d'une partie avant de lancer un niveau. */
    init_player(player, player->width, player->height);
    *previous_space_state = 0;
    *game_over = 0;
    *game_won = 0;
    *time_over = 0;
    *score = 0;
    *elapsed_frames = 0;
    *active_powerup_type = POWERUP_NONE;
    *powerup_frames_left = 0;
    *boss_phase_active = 0;
    *lives = PLAYER_START_LIVES;
    *player_invulnerability_frames = 0;
    *countdown_frames = COUNTDOWN_FRAMES;
    *score_recorded = 0;
    init_projectiles(projectiles);
    init_bubbles(bubbles, level_config);
    init_powerup(powerup);
    init_heart_pickup(heart);
    init_vertical_laser(laser);
    init_effects(effects);
    reset_boss(boss);
    reset_boss_projectiles(boss_projectiles);
}

static void start_boss_phase(Bubble bubbles[MAX_BUBBLES], Boss *boss,
                             BossProjectile boss_projectiles[BOSS_MAX_PROJECTILES],
                             int level_index, int *boss_phase_active)
{
    int i;

    for (i = 0; i < MAX_BUBBLES; ++i)
    {
        bubbles[i].active = 0;
    }

    init_boss(boss, level_index);
    reset_boss_projectiles(boss_projectiles);
    *boss_phase_active = 1;
}

static void handle_player_damage(Player *player, Projectile projectiles[MAX_PROJECTILES],
                                 BossProjectile boss_projectiles[BOSS_MAX_PROJECTILES],
                                 Effect effects[MAX_EFFECTS],
                                 int boss_phase_active, int *lives, int *player_invulnerability_frames,
                                 int *game_over, int *has_saved_game)
{
    if (*player_invulnerability_frames > 0)
    {
        return;
    }

    (void) projectiles;
    spawn_effect(effects, player->x + player->width / 2, player->y + player->height / 2, EFFECT_PLAYER_SIZE);
    (*lives)--;
    if (*lives <= 0)
    {
        *lives = 0;
        *game_over = 1;
        *has_saved_game = 0;
        return;
    }

    if (boss_phase_active)
    {
        reset_boss_projectiles(boss_projectiles);
    }
    *player_invulnerability_frames = PLAYER_INVULNERABILITY_FRAMES;
}

void run_game(void)
{
    BITMAP *buffer;
    BITMAP *backgrounds[TOTAL_LEVELS];
    BITMAP *ship;
    BITMAP *normal_projectile;
    BITMAP *wide_projectile;
    BITMAP *boss_projectile_sprite;
    BITMAP *powerup_sprite;
    BITMAP *heart_sprite;
    BITMAP *effect_frames[EFFECT_FRAME_COUNT];
    BITMAP *planet_assets[PLANET_ASSET_COUNT];
    BITMAP *boss_frames[BOSS_FRAME_COUNT];
    Star stars[STAR_COUNT];
    Projectile projectiles[MAX_PROJECTILES];
    BossProjectile boss_projectiles[BOSS_MAX_PROJECTILES];
    Bubble bubbles[MAX_BUBBLES];
    PowerUp powerup;
    HeartPickup heart;
    Boss boss;
    VerticalLaser laser;
    Effect effects[MAX_EFFECTS];
    Player player;
    int menu_selection;
    int previous_space_state;
    int previous_up_state;
    int previous_down_state;
    int previous_left_state;
    int previous_right_state;
    int previous_enter_state;
    int previous_fullscreen_state;
    int game_over;
    int game_won;
    int time_over;
    int done;
    int selected_level;
    int unlocked_level_count;
    int has_saved_game;
    int has_previous_game;
    int last_played_level;
    int fullscreen_enabled;
    int applied_fullscreen;
    int score;
    int elapsed_frames;
    int remaining_frames;
    int remaining_seconds;
    int countdown_frames;
    int powerup_frames_left;
    int wide_shot_active;
    int boss_phase_active;
    int lives;
    int player_invulnerability_frames;
    int score_recorded;
    int combo_hits;
    int combo_timer;
    int combo_message_timer;
    int score_gained;
    int combo_gain;
    int bubble_respawn_remaining;
    int bubble_respawn_timer;
    int leaderboard_scores[LEADERBOARD_SIZE];
    int leaderboard_levels[LEADERBOARD_SIZE];
    GameState state;
    GameState paused_state;
    PowerUpType active_powerup_type;
    PowerUpType collected_powerup;
    const LevelConfig *current_level_config;
    char boss_filename[64];
    char effect_filename[64];
    int i;

    /* Initialisation generale du programme et des ressources graphiques. */
    srand((unsigned int) time(NULL));
    fullscreen_enabled = initialisation_allegro();

    buffer = create_bitmap(SCREEN_WIDTH, SCREEN_HEIGHT);
    load_level_backgrounds(backgrounds);
    ship = load_required_bitmap("assets/vaisseau/vaisseau.bmp");
    normal_projectile = load_required_bitmap("assets/projectiles/projectile_normal.bmp");
    wide_projectile = load_required_bitmap("assets/projectiles/projectile_large.bmp");
    boss_projectile_sprite = load_required_bitmap("assets/projectiles/projectile_boss.bmp");
    powerup_sprite = load_required_bitmap("assets/items/tir_large.bmp");
    heart_sprite = load_required_bitmap("assets/items/coeur.bmp");
    for (i = 0; i < EFFECT_FRAME_COUNT; ++i)
    {
        uszprintf(effect_filename, sizeof(effect_filename), "assets/effects/impact_%d.bmp", i + 1);
        effect_frames[i] = load_required_bitmap(effect_filename);
    }
    planet_assets[0] = load_required_bitmap("assets/planetes/planete_bleue.bmp");
    planet_assets[1] = load_required_bitmap("assets/planetes/planete_violette.bmp");
    planet_assets[2] = load_required_bitmap("assets/planetes/planete_rouge.bmp");
    for (i = 0; i < BOSS_FRAME_COUNT; ++i)
    {
        uszprintf(boss_filename, sizeof(boss_filename), "assets/boss/croiseur_%d.bmp", i + 1);
        boss_frames[i] = load_required_bitmap(boss_filename);
    }

    if (buffer == NULL)
    {
        allegro_message("Impossible de creer le buffer");
        allegro_exit();
        exit(EXIT_FAILURE);
    }

    init_player(&player, PLAYER_WIDTH, PLAYER_HEIGHT);
    menu_selection = MENU_NEW_GAME;
    previous_space_state = 0;
    previous_up_state = 0;
    previous_down_state = 0;
    previous_left_state = 0;
    previous_right_state = 0;
    previous_enter_state = 0;
    previous_fullscreen_state = 0;
    game_over = 0;
    game_won = 0;
    time_over = 0;
    done = 0;
    selected_level = 0;
    unlocked_level_count = get_level_count();
    has_saved_game = 0;
    has_previous_game = 0;
    last_played_level = selected_level;
    score = 0;
    elapsed_frames = 0;
    powerup_frames_left = 0;
    wide_shot_active = 0;
    boss_phase_active = 0;
    lives = PLAYER_START_LIVES;
    player_invulnerability_frames = 0;
    score_recorded = 0;
    combo_hits = 0;
    combo_timer = 0;
    combo_message_timer = 0;
    score_gained = 0;
    combo_gain = 0;
    bubble_respawn_remaining = 0;
    bubble_respawn_timer = 0;
    state = STATE_MENU;
    active_powerup_type = POWERUP_NONE;
    current_level_config = get_level_config(selected_level);
    remaining_frames = current_level_config->time_limit_seconds * 60;
    remaining_seconds = current_level_config->time_limit_seconds;
    countdown_frames = COUNTDOWN_FRAMES;

    init_stars(stars);
    init_projectiles(projectiles);
    init_bubbles(bubbles, current_level_config);
    init_powerup(&powerup);
    init_heart_pickup(&heart);
    init_vertical_laser(&laser);
    init_effects(effects);
    reset_boss(&boss);
    reset_boss_projectiles(boss_projectiles);
    load_leaderboard(leaderboard_scores, leaderboard_levels);
    paused_state = STATE_PLAYING;

    /* Boucle principale : on lit les entrees, on met a jour le jeu puis on dessine. */
    while (!done)
    {
        if (key[KEY_F11] && !previous_fullscreen_state)
        {
            applied_fullscreen = apply_display_mode(!fullscreen_enabled);
            if (applied_fullscreen >= 0)
            {
                fullscreen_enabled = applied_fullscreen;
            }
        }

        if (state == STATE_MENU)
        {
            /* Navigation dans la grille 2x2 du menu principal. */
            if (key[KEY_UP] && !previous_up_state)
            {
                menu_selection = (menu_selection + MENU_COUNT - 2) % MENU_COUNT;
            }
            if (key[KEY_DOWN] && !previous_down_state)
            {
                menu_selection = (menu_selection + 2) % MENU_COUNT;
            }
            if ((key[KEY_LEFT] && !previous_left_state) || (key[KEY_RIGHT] && !previous_right_state))
            {
                menu_selection = menu_selection % 2 == 0 ? menu_selection + 1 : menu_selection - 1;
            }
            if (key[KEY_ENTER] && !previous_enter_state)
            {
                /* Chaque option du menu change l'etat courant du jeu. */
                if (menu_selection == MENU_NEW_GAME)
                {
                    current_level_config = get_level_config(selected_level);
                    reset_game(projectiles, bubbles, boss_projectiles, &powerup, &heart, &boss, &laser, effects,
                               &player, current_level_config,
                               &previous_space_state, &game_over, &game_won, &time_over, &score, &elapsed_frames,
                               &active_powerup_type, &powerup_frames_left, &boss_phase_active,
                               &lives, &player_invulnerability_frames, &countdown_frames, &score_recorded);
                    has_saved_game = 1;
                    has_previous_game = 1;
                    last_played_level = selected_level;
                    bubble_respawn_remaining = 0;
                    bubble_respawn_timer = 0;
                    reset_combo(&combo_hits, &combo_timer, &combo_message_timer);
                    paused_state = STATE_COUNTDOWN;
                    state = STATE_COUNTDOWN;
                }
                else if (menu_selection == MENU_CONTINUE)
                {
                    if (has_saved_game && !game_over && !game_won)
                    {
                        state = paused_state;
                        previous_space_state = 0;
                    }
                    else if (has_previous_game)
                    {
                        selected_level = last_played_level;
                        current_level_config = get_level_config(selected_level);
                        reset_game(projectiles, bubbles, boss_projectiles, &powerup, &heart, &boss, &laser, effects,
                                   &player, current_level_config,
                                   &previous_space_state, &game_over, &game_won, &time_over, &score, &elapsed_frames,
                                   &active_powerup_type, &powerup_frames_left, &boss_phase_active,
                                   &lives, &player_invulnerability_frames, &countdown_frames, &score_recorded);
                        has_saved_game = 1;
                        bubble_respawn_remaining = 0;
                        bubble_respawn_timer = 0;
                        reset_combo(&combo_hits, &combo_timer, &combo_message_timer);
                        paused_state = STATE_COUNTDOWN;
                        state = STATE_COUNTDOWN;
                    }
                }
                else if (menu_selection == MENU_CHANGE_LEVEL)
                {
                    state = STATE_LEVEL_SELECT;
                }
                else if (menu_selection == MENU_LEADERBOARD)
                {
                    state = STATE_LEADERBOARD;
                }
            }
            if (key[KEY_ESC])
            {
                done = 1;
            }
        }
        else if (state == STATE_LEVEL_SELECT)
        {
            /* Choix du niveau seulement parmi ceux deja debloques. */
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
            if (key[KEY_LEFT] && !previous_left_state)
            {
                selected_level -= LEVELS_PER_CHAPTER;
                if (selected_level < 0)
                {
                    selected_level += get_level_count();
                }
            }
            if (key[KEY_RIGHT] && !previous_right_state)
            {
                selected_level += LEVELS_PER_CHAPTER;
                if (selected_level >= get_level_count())
                {
                    selected_level -= get_level_count();
                }
            }
            if ((key[KEY_ENTER] && !previous_enter_state) && selected_level < unlocked_level_count)
            {
                current_level_config = get_level_config(selected_level);
                reset_game(projectiles, bubbles, boss_projectiles, &powerup, &heart, &boss, &laser, effects,
                           &player, current_level_config,
                           &previous_space_state, &game_over, &game_won, &time_over, &score, &elapsed_frames,
                           &active_powerup_type, &powerup_frames_left, &boss_phase_active,
                           &lives, &player_invulnerability_frames, &countdown_frames, &score_recorded);
                has_saved_game = 1;
                has_previous_game = 1;
                last_played_level = selected_level;
                bubble_respawn_remaining = 0;
                bubble_respawn_timer = 0;
                reset_combo(&combo_hits, &combo_timer, &combo_message_timer);
                paused_state = STATE_COUNTDOWN;
                state = STATE_COUNTDOWN;
            }
            if (key[KEY_ESC])
            {
                state = STATE_MENU;
            }
        }
        else if (state == STATE_RULES)
        {
            /* Retour simple vers le menu depuis l'ecran des regles. */
            if ((key[KEY_ENTER] && !previous_enter_state) || key[KEY_ESC])
            {
                state = STATE_MENU;
            }
        }
        else if (state == STATE_COUNTDOWN)
        {
            if (key[KEY_ESC])
            {
                paused_state = STATE_COUNTDOWN;
                state = STATE_MENU;
            }
            else
            {
                update_stars(stars);
                draw_countdown_screen(buffer, (countdown_frames + 59) / 60);
                countdown_frames--;
                if (countdown_frames <= 0)
                {
                    countdown_frames = 0;
                    paused_state = STATE_PLAYING;
                    state = STATE_PLAYING;
                }
            }
        }
        else if (state == STATE_VICTORY)
        {
            update_stars(stars);
            remaining_frames = current_level_config->time_limit_seconds * 60 - elapsed_frames;
            if (remaining_frames < 0)
            {
                remaining_frames = 0;
            }
            remaining_seconds = (remaining_frames + 59) / 60;
            draw_victory_screen(buffer, stars, score, selected_level, remaining_seconds);
            if (key[KEY_ENTER] && !previous_enter_state)
            {
                if (selected_level + 1 < unlocked_level_count)
                {
                    selected_level++;
                }
                state = STATE_MENU;
            }
        }
        else if (state == STATE_DEFEAT)
        {
            update_stars(stars);
            draw_defeat_screen(buffer, stars, score, lives, time_over);
            if (key[KEY_ENTER] && !previous_enter_state)
            {
                state = STATE_MENU;
            }
        }
        else if (state == STATE_LEADERBOARD)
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
                /* Echap met la partie en pause en revenant au menu. */
                paused_state = STATE_PLAYING;
                state = STATE_MENU;
                previous_space_state = 0;
            }
            else
            {
                current_level_config = get_level_config(selected_level);

                /* Le joueur peut encore se deplacer et tirer tant que la partie continue. */
                if (!game_over && !game_won && key[KEY_A])
                {
                    move_player_left(&player);
                }
                if (!game_over && !game_won && key[KEY_D])
                {
                    move_player_right(&player);
                }
                clamp_player(&player);

                if (!game_over && !game_won)
                {
                    if (player_invulnerability_frames > 0)
                    {
                        player_invulnerability_frames--;
                    }

                    if (powerup_frames_left > 0)
                    {
                        powerup_frames_left--;
                        if (powerup_frames_left <= 0)
                        {
                            active_powerup_type = POWERUP_NONE;
                        }
                    }
                    if (combo_timer > 0)
                    {
                        combo_timer--;
                    }
                    else
                    {
                        combo_hits = 0;
                    }
                    if (combo_message_timer > 0)
                    {
                        combo_message_timer--;
                    }

                    update_powerup(&powerup);
                    update_heart_pickup(&heart);
                    collected_powerup = collect_powerup(&powerup, &player);
                    if (collected_powerup != POWERUP_NONE)
                    {
                        active_powerup_type = collected_powerup;
                        powerup_frames_left = POWERUP_DURATION_FRAMES;
                        spawn_effect(effects,
                                     player.x + player.width / 2,
                                     player.y + player.height / 2,
                                     EFFECT_PLAYER_SIZE);
                    }
                    if (lives < PLAYER_MAX_LIVES && collect_heart_pickup(&heart, &player))
                    {
                        lives++;
                        spawn_effect(effects,
                                     player.x + player.width / 2,
                                     player.y + player.height / 2,
                                     EFFECT_PLAYER_SIZE);
                    }
                }

                wide_shot_active = active_powerup_type == POWERUP_WIDE_SHOT && powerup_frames_left > 0;
                if (!game_over && !game_won && key[KEY_SPACE] && !previous_space_state)
                {
                    fire_projectile(projectiles, player.x, player.width, player.y, wide_shot_active);
                }
                previous_space_state = key[KEY_SPACE];

                update_stars(stars);
                update_effects(effects);
                if (!game_over && !game_won)
                {
                    /* Le compte a rebours avance frame par frame tant que le niveau est actif. */
                    elapsed_frames++;
                    remaining_frames = current_level_config->time_limit_seconds * 60 - elapsed_frames;
                    if (remaining_frames <= 0)
                    {
                        remaining_frames = 0;
                        time_over = 1;
                        game_over = 1;
                        has_saved_game = 0;
                    }
                    update_projectiles(projectiles);
                    update_vertical_laser(&laser, selected_level);
                    if (player_hit_by_vertical_laser(&laser, &player))
                    {
                        handle_player_damage(&player, projectiles, boss_projectiles, effects, boss_phase_active,
                                             &lives, &player_invulnerability_frames,
                                             &game_over, &has_saved_game);
                    }

                    if (!game_over && boss_phase_active)
                    {
                        update_boss(&boss, boss_projectiles, selected_level);
                        score += handle_projectile_boss_collisions(projectiles, &boss, effects);

                        if (player_hit_by_boss_attack(&player, &boss, boss_projectiles))
                        {
                            handle_player_damage(&player, projectiles, boss_projectiles, effects, boss_phase_active,
                                                 &lives, &player_invulnerability_frames,
                                                 &game_over, &has_saved_game);
                        }

                        if (boss.defeated)
                        {
                            game_won = 1;
                            has_saved_game = 0;
                            reset_boss_projectiles(boss_projectiles);
                        }
                    }
                    else if (!game_over)
                    {
                        update_bubbles(bubbles, current_level_config);
                        score_gained = handle_projectile_bubble_collisions(projectiles, bubbles,
                                                                            current_level_config, effects);
                        if (score_gained > 0)
                        {
                            combo_hits += score_gained / 10;
                            combo_timer = COMBO_TIMER_FRAMES;
                            if (combo_hits >= COMBO_REQUIRED_HITS)
                            {
                                combo_gain = COMBO_BONUS_SCORE;
                                score_gained += combo_gain;
                                combo_message_timer = COMBO_MESSAGE_FRAMES;
                                combo_hits = 0;
                                combo_timer = 0;
                            }
                        }
                        score += score_gained;

                        /* Une collision entre une bulle et le vaisseau termine la partie. */
                        if (player_hit_by_bubble(&player, bubbles))
                        {
                            handle_player_damage(&player, projectiles, boss_projectiles, effects, boss_phase_active,
                                                 &lives, &player_invulnerability_frames,
                                                 &game_over, &has_saved_game);
                        }

                        if (!game_over && score >= current_level_config->target_score)
                        {
                            bubble_respawn_remaining = 0;
                            bubble_respawn_timer = 0;
                            if (level_has_boss(selected_level))
                            {
                                start_boss_phase(bubbles, &boss, boss_projectiles, selected_level, &boss_phase_active);
                            }
                            else
                            {
                                game_won = 1;
                                has_saved_game = 0;
                            }
                        }
                        else
                        {
                            /* La vague suivante revient progressivement, bulle par bulle. */
                            if (bubble_respawn_remaining <= 0 && count_active_bubbles(bubbles) == 0)
                            {
                                bubble_respawn_remaining = current_level_config->bubble_count;
                                bubble_respawn_timer = 0;
                            }
                            if (bubble_respawn_remaining > 0)
                            {
                                if (bubble_respawn_timer > 0)
                                {
                                    bubble_respawn_timer--;
                                }
                                else if (spawn_wave_bubble(bubbles, current_level_config,
                                                           current_level_config->bubble_count
                                                           - bubble_respawn_remaining))
                                {
                                    bubble_respawn_remaining--;
                                    bubble_respawn_timer = BUBBLE_RESPAWN_DELAY_FRAMES;
                                }
                                else
                                {
                                    bubble_respawn_timer = 15;
                                }
                            }
                        }
                    }
                }

                if (game_won)
                {
                    if (!score_recorded)
                    {
                        register_score(leaderboard_scores, leaderboard_levels, score, selected_level);
                        save_leaderboard(leaderboard_scores, leaderboard_levels);
                        score_recorded = 1;
                    }
                    state = STATE_VICTORY;
                }
                else if (game_over)
                {
                    if (!score_recorded)
                    {
                        register_score(leaderboard_scores, leaderboard_levels, score, selected_level);
                        save_leaderboard(leaderboard_scores, leaderboard_levels);
                        score_recorded = 1;
                    }
                    state = STATE_DEFEAT;
                }

                if (state == STATE_PLAYING)
                {
                    /* Affichage de la scene de jeu et des informations utiles au joueur. */
                    remaining_frames = current_level_config->time_limit_seconds * 60 - elapsed_frames;
                    if (remaining_frames < 0)
                    {
                        remaining_frames = 0;
                    }
                    remaining_seconds = (remaining_frames + 59) / 60;
                    draw_scrolling_background(buffer, stars, backgrounds[selected_level], elapsed_frames);
                    draw_background_animation(buffer, selected_level, elapsed_frames);
                    draw_bubbles(buffer, bubbles, planet_assets, selected_level);
                    draw_powerup(buffer, &powerup, powerup_sprite);
                    draw_heart_pickup(buffer, &heart, heart_sprite);
                    draw_projectiles(buffer, projectiles, normal_projectile, wide_projectile);
                    draw_boss(buffer, &boss, boss_frames);
                    draw_boss_projectiles(buffer, boss_projectiles, boss_projectile_sprite);
                    draw_vertical_laser(buffer, &laser);
                    draw_effects(buffer, effects, effect_frames);
                    draw_combo_message(buffer, combo_message_timer, combo_gain);
                    if (player_invulnerability_frames <= 0 || (player_invulnerability_frames / 6) % 2 == 0)
                    {
                        draw_ship(buffer, ship, &player);
                    }
                    draw_arcade_hud(buffer, selected_level, score, current_level_config->target_score,
                                    remaining_seconds, lives, PLAYER_MAX_LIVES,
                                    boss_phase_active, boss.hp, boss.max_hp, count_active_bubbles(bubbles),
                                    active_powerup_type, powerup_frames_left, heart_sprite, fullscreen_enabled);
                }
            }
        }

        if (state == STATE_MENU)
        {
            update_stars(stars);
            draw_menu(buffer, stars, menu_selection,
                      (has_saved_game && !game_over && !game_won) || has_previous_game,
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
        else if (state == STATE_LEADERBOARD)
        {
            update_stars(stars);
            draw_leaderboard(buffer, stars, leaderboard_scores, leaderboard_levels);
        }

        /* Envoi du buffer hors ecran vers la fenetre pour eviter le scintillement. */
        blit(buffer, screen, 0, 0, 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT);
        previous_up_state = key[KEY_UP];
        previous_down_state = key[KEY_DOWN];
        previous_left_state = key[KEY_LEFT];
        previous_right_state = key[KEY_RIGHT];
        previous_enter_state = key[KEY_ENTER];
        previous_fullscreen_state = key[KEY_F11];
        rest(16);
    }

    /* Liberation propre des ressources avant de quitter. */
    if (ship != NULL)
    {
        destroy_bitmap(ship);
    }
    if (normal_projectile != NULL)
    {
        destroy_bitmap(normal_projectile);
    }
    if (wide_projectile != NULL)
    {
        destroy_bitmap(wide_projectile);
    }
    if (boss_projectile_sprite != NULL)
    {
        destroy_bitmap(boss_projectile_sprite);
    }
    if (powerup_sprite != NULL)
    {
        destroy_bitmap(powerup_sprite);
    }
    if (heart_sprite != NULL)
    {
        destroy_bitmap(heart_sprite);
    }
    for (i = 0; i < EFFECT_FRAME_COUNT; ++i)
    {
        if (effect_frames[i] != NULL)
        {
            destroy_bitmap(effect_frames[i]);
        }
    }
    for (i = 0; i < BOSS_FRAME_COUNT; ++i)
    {
        if (boss_frames[i] != NULL)
        {
            destroy_bitmap(boss_frames[i]);
        }
    }
    for (i = 0; i < PLANET_ASSET_COUNT; ++i)
    {
        if (planet_assets[i] != NULL)
        {
            destroy_bitmap(planet_assets[i]);
        }
    }
    for (i = 0; i < TOTAL_LEVELS; ++i)
    {
        if (backgrounds[i] != NULL)
        {
            destroy_bitmap(backgrounds[i]);
        }
    }
    destroy_bitmap(buffer);
    allegro_exit();
}
