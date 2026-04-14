#include "level.h"
#include "config.h"

/* Tableau fixe des niveaux : plus on avance, plus les vagues sont denses et l'objectif augmente. */
static const LevelConfig LEVELS[TOTAL_LEVELS] =
{
    {1, 68, 72, 1, 0, 16, 60},
    {2, 62, 68, 1, 0, 17, 120},
    {2, 56, 64, 1, 1, 18, 180},
    {3, 52, 60, 1, 1, 19, 260},
    {3, 48, 56, 2, 1, 20, 340}
};

int get_level_count(void)
{
    /* Permet au reste du jeu de connaitre le nombre de niveaux disponibles. */
    return TOTAL_LEVELS;
}

const LevelConfig *get_level_config(int level_index)
{
    /* Protege l'acces au tableau de niveaux en bornant l'indice. */
    if (level_index < 0)
    {
        level_index = 0;
    }
    if (level_index >= TOTAL_LEVELS)
    {
        level_index = TOTAL_LEVELS - 1;
    }

    return &LEVELS[level_index];
}
