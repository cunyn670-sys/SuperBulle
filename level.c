#include "level.h"
#include "config.h"

/* Trois chapitres de cinq niveaux avec des rythmes de bulles differents. */
static const LevelConfig LEVELS[TOTAL_LEVELS] =
{
    {1, 68, 76, 1, 0, 22, 60},
    {2, 58, 68, 1, 0, 23, 120},
    {2, 72, 84, 1, 0, 21, 170},
    {3, 48, 58, 1, 1, 25, 260},
    {3, 56, 64, 1, 1, 22, 330},

    {2, 42, 50, 2, 1, 24, 220},
    {3, 62, 72, 1, 0, 26, 300},
    {4, 44, 52, 1, 1, 23, 380},
    {3, 70, 82, 2, 0, 20, 420},
    {4, 50, 60, 2, 1, 25, 500},

    {3, 38, 48, 2, 2, 26, 420},
    {4, 64, 76, 1, 1, 22, 500},
    {5, 42, 52, 1, 2, 24, 580},
    {4, 72, 88, 2, 1, 21, 620},
    {5, 48, 62, 2, 2, 25, 680}
};

static const char *CHAPTER_NAMES[TOTAL_CHAPTERS] =
{
    "Orbites calmes",
    "Ceinture mobile",
    "Nebuleuse rapide"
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

int get_level_chapter(int level_index)
{
    if (level_index < 0)
    {
        level_index = 0;
    }
    if (level_index >= TOTAL_LEVELS)
    {
        level_index = TOTAL_LEVELS - 1;
    }

    return level_index / LEVELS_PER_CHAPTER + 1;
}

int get_level_number_in_chapter(int level_index)
{
    if (level_index < 0)
    {
        level_index = 0;
    }
    if (level_index >= TOTAL_LEVELS)
    {
        level_index = TOTAL_LEVELS - 1;
    }

    return level_index % LEVELS_PER_CHAPTER + 1;
}

const char *get_chapter_name(int level_index)
{
    int chapter_index;

    chapter_index = get_level_chapter(level_index) - 1;
    if (chapter_index < 0)
    {
        chapter_index = 0;
    }
    if (chapter_index >= TOTAL_CHAPTERS)
    {
        chapter_index = TOTAL_CHAPTERS - 1;
    }

    return CHAPTER_NAMES[chapter_index];
}
