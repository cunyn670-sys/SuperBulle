#ifndef SUPER_BULLE_LEVEL_H
#define SUPER_BULLE_LEVEL_H

typedef struct
{
    int bubble_count;
    int min_size;
    int max_size;
    int base_horizontal_speed;
    int speed_bonus;
    int bounce_strength;
    int target_score;
    int time_limit_seconds;
} LevelConfig;

int get_level_count(void);
const LevelConfig *get_level_config(int level_index);
int get_level_chapter(int level_index);
int get_level_number_in_chapter(int level_index);
const char *get_chapter_name(int level_index);
int level_has_boss(int level_index);

#endif //SUPER_BULLE_LEVEL_H
