#ifndef SUPER_BULLE_PLAYER_H
#define SUPER_BULLE_PLAYER_H

typedef struct
{
    int x;
    int y;
    int width;
    int height;
} Player;

void init_player(Player *player, int width, int height);
void move_player_left(Player *player);
void move_player_right(Player *player);
void clamp_player(Player *player);

#endif //SUPER_BULLE_PLAYER_H
