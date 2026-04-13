#include "player.h"
#include "config.h"

void init_player(Player *player, int width, int height)
{
    player->width = width;
    player->height = height;
    player->x = (SCREEN_WIDTH - width) / 2;
    player->y = SCREEN_HEIGHT - 90;
}

void move_player_left(Player *player)
{
    player->x -= SHIP_SPEED;
}

void move_player_right(Player *player)
{
    player->x += SHIP_SPEED;
}

void clamp_player(Player *player)
{
    if (player->x < 0)
    {
        player->x = 0;
    }
    if (player->x > SCREEN_WIDTH - player->width)
    {
        player->x = SCREEN_WIDTH - player->width;
    }
}
