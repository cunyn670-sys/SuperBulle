#include "level.h"
#include "config.h"

/* Trois chapitres de cinq niveaux avec des rythmes de bulles differents. */
static const LevelConfig LEVELS[TOTAL_LEVELS] =
{
    {1, 68, 76, 1, 0, 22, 70, 105},
    {2, 58, 68, 1, 1, 23, 130, 115},
    {2, 72, 84, 1, 1, 21, 180, 125},
    {3, 48, 58, 2, 1, 25, 280, 140},
    {3, 56, 64, 2, 1, 22, 360, 150},

    {2, 42, 50, 2, 2, 24, 240, 135},
    {3, 62, 72, 2, 1, 26, 320, 145},
    {4, 44, 52, 2, 2, 23, 410, 158},
    {3, 70, 82, 2, 1, 20, 450, 168},
    {4, 50, 60, 2, 2, 25, 540, 182},

    {3, 38, 48, 2, 3, 26, 450, 158},
    {4, 64, 76, 2, 2, 22, 530, 172},
    {5, 42, 52, 2, 3, 24, 620, 185},
    {4, 72, 88, 2, 2, 21, 660, 195},
    {5, 48, 62, 3, 2, 25, 730, 210}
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

int level_has_boss(int level_index)
{
    if (level_index < 0)
    {
        level_index = 0;
    }
    if (level_index >= TOTAL_LEVELS)
    {
        level_index = TOTAL_LEVELS - 1;
    }

    return (level_index + 1) % LEVELS_PER_CHAPTER == 0;
}
