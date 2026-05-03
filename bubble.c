#include <stdlib.h>
#include "bubble.h"
#include "config.h"

static int random_horizontal_speed(const LevelConfig *config)
{
    /* La vitesse laterale depend de la difficulte du niveau. */
    return config->base_horizontal_speed + rand() % (config->speed_bonus + 1);
}

static int find_free_bubble_slot(Bubble bubbles[MAX_BUBBLES])
{
    int i;

    /* Cherche une case libre pour une nouvelle bulle issue d'une division. */
    for (i = 0; i < MAX_BUBBLES; ++i)
    {
        if (!bubbles[i].active)
        {
            return i;
        }
    }

    return -1;
}

void init_bubbles(Bubble bubbles[MAX_BUBBLES], const LevelConfig *config)
{
    int i;
    int j;
    int candidate_x;
    int overlap;
    int attempts;

    /* Reinitialise completement le tableau avant de creer une nouvelle vague. */
    for (i = 0; i < MAX_BUBBLES; ++i)
    {
        bubbles[i].active = 0;
        bubbles[i].split_count = 0;
        bubbles[i].floor_bounce_count = 0;
        bubbles[i].x = 0;
        bubbles[i].y = 0;
    }

    /* Cree uniquement le nombre de bulles prevu par le niveau. */
    for (i = 0; i < config->bubble_count; ++i)
    {
        bubbles[i].width = config->min_size + rand() % (config->max_size - config->min_size + 1);
        bubbles[i].height = bubbles[i].width;

        overlap = 1;
        attempts = 0;
        while (overlap && attempts < 80)
        {
            overlap = 0;
            attempts++;
            candidate_x = rand() % (SCREEN_WIDTH - bubbles[i].width);
            for (j = 0; j < i; ++j)
            {
                if (abs(candidate_x - bubbles[j].x) < bubbles[i].width + 30)
                {
                    overlap = 1;
                    break;
                }
            }
        }
        if (overlap)
        {
            candidate_x = (i + 1) * SCREEN_WIDTH / (config->bubble_count + 1) - bubbles[i].width / 2;
        }

        bubbles[i].x = candidate_x;
        bubbles[i].y = 70 + (i % 2) * 60;
        bubbles[i].dx = (rand() % 2 == 0 ? 1 : -1) * random_horizontal_speed(config);
        bubbles[i].dy = -(config->bounce_strength - (rand() % 3));
        bubbles[i].split_count = 0;
        bubbles[i].floor_bounce_count = 0;
        bubbles[i].active = 1;

        if (bubbles[i].x < 0)
        {
            bubbles[i].x = 0;
        }
        if (bubbles[i].x > SCREEN_WIDTH - bubbles[i].width)
        {
            bubbles[i].x = SCREEN_WIDTH - bubbles[i].width;
        }
    }
}

void update_bubbles(Bubble bubbles[MAX_BUBBLES], const LevelConfig *config)
{
    int i;
    int max_x;
    int max_y;

    /* Chaque bulle subit un mouvement horizontal et une gravite verticale. */
    for (i = 0; i < MAX_BUBBLES; ++i)
    {
        if (!bubbles[i].active)
        {
            continue;
        }

        max_x = SCREEN_WIDTH - bubbles[i].width;
        max_y = SCREEN_HEIGHT - bubbles[i].height;

        bubbles[i].x += bubbles[i].dx;
        bubbles[i].y += bubbles[i].dy;
        bubbles[i].dy += GRAVITY;

        if (bubbles[i].x <= 0)
        {
            bubbles[i].x = 0;
            bubbles[i].dx = random_horizontal_speed(config);
        }
        else if (bubbles[i].x >= max_x)
        {
            bubbles[i].x = max_x;
            bubbles[i].dx = -random_horizontal_speed(config);
        }

        if (bubbles[i].y >= max_y)
        {
            /* Au sol la bulle rebondit, mais disparait au bout de 3 rebonds. */
            bubbles[i].y = max_y;
            bubbles[i].floor_bounce_count++;
            if (bubbles[i].floor_bounce_count >= 3)
            {
                bubbles[i].active = 0;
                continue;
            }
            bubbles[i].dy = -(config->bounce_strength - bubbles[i].split_count * 2 - (rand() % 2));
        }

        if (bubbles[i].y <= 0)
        {
            bubbles[i].y = 0;
            if (bubbles[i].dy < 0)
            {
                bubbles[i].dy = -bubbles[i].dy;
            }
        }

        /* Petite variation aleatoire pour eviter des trajectoires trop mecaniques. */
        if (rand() % 120 == 0)
        {
            bubbles[i].dx = (rand() % (3 + config->speed_bonus)) - 1;
            if (bubbles[i].dx == 0)
            {
                bubbles[i].dx = (rand() % 2 == 0 ? 1 : -1) * random_horizontal_speed(config);
            }
        }
    }
}

void split_bubble(Bubble bubbles[MAX_BUBBLES], int bubble_index, const LevelConfig *config)
{
    int new_index;
    int new_size;
    int speed;
    Bubble *bubble;

    bubble = &bubbles[bubble_index];
    if (!bubble->active)
    {
        return;
    }

    /* Une bulle disparait apres 2 divisions au lieu de se diviser encore. */
    if (bubble->split_count >= 2 || bubble->width <= 18)
    {
        bubble->active = 0;
        return;
    }

    /* On cree deux bulles filles plus petites qui repartent de part et d'autre. */
    new_index = find_free_bubble_slot(bubbles);
    if (new_index == -1)
    {
        bubble->active = 0;
        return;
    }

    new_size = bubble->width / 2;
    if (new_size < 16)
    {
        new_size = 16;
    }

    speed = random_horizontal_speed(config);
    if (speed < 1)
    {
        speed = 1;
    }

    bubbles[new_index].x = bubble->x + new_size / 2;
    bubbles[new_index].y = bubble->y + bubble->height - new_size;
    bubbles[new_index].width = new_size;
    bubbles[new_index].height = new_size;
    bubbles[new_index].dx = speed;
    bubbles[new_index].dy = -(config->bounce_strength - (bubble->split_count + 1) * 2);
    bubbles[new_index].split_count = bubble->split_count + 1;
    bubbles[new_index].floor_bounce_count = 0;
    bubbles[new_index].active = 1;

    bubble->y = bubble->y + bubble->height - new_size;
    bubble->width = new_size;
    bubble->height = new_size;
    bubble->dx = -speed;
    bubble->dy = -(config->bounce_strength - (bubble->split_count + 1) * 2);
    bubble->split_count++;
    bubble->floor_bounce_count = 0;

    if (bubbles[new_index].x > SCREEN_WIDTH - bubbles[new_index].width)
    {
        bubbles[new_index].x = SCREEN_WIDTH - bubbles[new_index].width;
    }
    if (bubble->x < 0)
    {
        bubble->x = 0;
    }
}

int count_active_bubbles(const Bubble bubbles[MAX_BUBBLES])
{
    int i;
    int count;

    /* Compte les bulles encore visibles a l'ecran. */
    count = 0;
    for (i = 0; i < MAX_BUBBLES; ++i)
    {
        if (bubbles[i].active)
        {
            count++;
        }
    }

    return count;
}
