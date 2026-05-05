#include "player.h"
#include "config.h"

void init_player(Player *player, int width, int height)
{
    /* Place le vaisseau au centre en bas de l'ecran. */
    player->width = width;
    player->height = height;
    player->x = (PLAYFIELD_WIDTH - width) / 2;
    player->y = SCREEN_HEIGHT - 90;
}

void move_player_left(Player *player)
{
    /* Deplacement horizontal simple vers la gauche. */
    player->x -= SHIP_SPEED;
}

void move_player_right(Player *player)
{
    /* Deplacement horizontal simple vers la droite. */
    player->x += SHIP_SPEED;
}

void clamp_player(Player *player)
{
    /* Empêche le joueur de sortir de la zone visible. */
    if (player->x < 0)
    {
        player->x = 0;
    }
    if (player->x > PLAYFIELD_WIDTH - player->width)
    {
        player->x = PLAYFIELD_WIDTH - player->width;
    }
}
