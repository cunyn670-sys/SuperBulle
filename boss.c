#include "boss.h"
#include "collision.h"

static void fire_boss_projectile(BossProjectile projectiles[BOSS_MAX_PROJECTILES], const Boss *boss,
                                 int origin_offset_x, int dx)
{
    int i;

    for (i = 0; i < BOSS_MAX_PROJECTILES; ++i)
    {
        if (!projectiles[i].active)
        {
            projectiles[i].active = 1;
            projectiles[i].width = BOSS_PROJECTILE_WIDTH;
            projectiles[i].height = BOSS_PROJECTILE_HEIGHT;
            projectiles[i].x = boss->x + boss->width / 2 - BOSS_PROJECTILE_WIDTH / 2 + origin_offset_x;
            projectiles[i].y = boss->y + boss->height - 4;
            projectiles[i].dx = dx;
            projectiles[i].dy = BOSS_PROJECTILE_SPEED;
            return;
        }
    }
}

void reset_boss(Boss *boss)
{
    boss->x = 0;
    boss->y = 0;
    boss->width = BOSS_WIDTH;
    boss->height = BOSS_HEIGHT;
    boss->dx = 0;
    boss->hp = 0;
    boss->max_hp = 0;
    boss->active = 0;
    boss->defeated = 0;
    boss->fire_cooldown = BOSS_FIRE_COOLDOWN;
    boss->animation_frame = 0;
    boss->hit_flash = 0;
}

void init_boss(Boss *boss, int level_index)
{
    boss->width = BOSS_WIDTH;
    boss->height = BOSS_HEIGHT;
    boss->x = (PLAYFIELD_WIDTH - boss->width) / 2;
    boss->y = 54;
    boss->dx = 3 + level_index / LEVELS_PER_CHAPTER;
    boss->max_hp = BOSS_BASE_HP + (level_index / LEVELS_PER_CHAPTER) * 10;
    boss->hp = boss->max_hp;
    boss->active = 1;
    boss->defeated = 0;
    boss->fire_cooldown = BOSS_FIRE_COOLDOWN;
    boss->animation_frame = 0;
    boss->hit_flash = 0;
}

void reset_boss_projectiles(BossProjectile projectiles[BOSS_MAX_PROJECTILES])
{
    int i;

    for (i = 0; i < BOSS_MAX_PROJECTILES; ++i)
    {
        projectiles[i].active = 0;
        projectiles[i].x = 0;
        projectiles[i].y = 0;
        projectiles[i].width = BOSS_PROJECTILE_WIDTH;
        projectiles[i].height = BOSS_PROJECTILE_HEIGHT;
        projectiles[i].dx = 0;
        projectiles[i].dy = BOSS_PROJECTILE_SPEED;
    }
}

void update_boss(Boss *boss, BossProjectile projectiles[BOSS_MAX_PROJECTILES], int level_index)
{
    int i;
    int max_x;

    if (!boss->active)
    {
        return;
    }

    boss->animation_frame++;
    if (boss->hit_flash > 0)
    {
        boss->hit_flash--;
    }

    max_x = PLAYFIELD_WIDTH - boss->width;
    boss->x += boss->dx;
    if (boss->x <= 20)
    {
        boss->x = 20;
        boss->dx = 2 + (level_index % 3);
    }
    else if (boss->x >= max_x - 20)
    {
        boss->x = max_x - 20;
        boss->dx = -(2 + (level_index % 3));
    }

    boss->fire_cooldown--;
    if (boss->fire_cooldown <= 0)
    {
        fire_boss_projectile(projectiles, boss, 0, 0);
        fire_boss_projectile(projectiles, boss, -boss->width / 4, -1 - level_index / LEVELS_PER_CHAPTER);
        fire_boss_projectile(projectiles, boss, boss->width / 4, 1 + level_index / LEVELS_PER_CHAPTER);
        if (level_index >= 9)
        {
            fire_boss_projectile(projectiles, boss, -boss->width / 2 + 28, -3);
            fire_boss_projectile(projectiles, boss, boss->width / 2 - 28, 3);
        }
        boss->fire_cooldown = BOSS_FIRE_COOLDOWN - (level_index / LEVELS_PER_CHAPTER) * 7;
        if (boss->fire_cooldown < 36)
        {
            boss->fire_cooldown = 36;
        }
    }

    for (i = 0; i < BOSS_MAX_PROJECTILES; ++i)
    {
        if (projectiles[i].active)
        {
            projectiles[i].x += projectiles[i].dx;
            projectiles[i].y += projectiles[i].dy;
            if (projectiles[i].y > SCREEN_HEIGHT
                || projectiles[i].x + projectiles[i].width < 0
                || projectiles[i].x > PLAYFIELD_WIDTH)
            {
                projectiles[i].active = 0;
            }
        }
    }
}

int handle_projectile_boss_collisions(Projectile projectiles[MAX_PROJECTILES], Boss *boss,
                                      Effect effects[MAX_EFFECTS])
{
    int i;
    int score_gained;
    int damage;

    if (!boss->active)
    {
        return 0;
    }

    score_gained = 0;
    for (i = 0; i < MAX_PROJECTILES; ++i)
    {
        if (!projectiles[i].active)
        {
            continue;
        }

        if (rectangles_overlap(projectiles[i].x, projectiles[i].y,
                               projectiles[i].width, projectiles[i].height,
                               boss->x, boss->y, boss->width, boss->height))
        {
            damage = projectiles[i].powered ? 2 : 1;
            boss->hp -= damage;
            boss->hit_flash = 10;
            spawn_effect(effects,
                         projectiles[i].x + projectiles[i].width / 2,
                         projectiles[i].y + projectiles[i].height / 2,
                         projectiles[i].powered ? EFFECT_PLAYER_SIZE : EFFECT_IMPACT_SIZE);
            projectiles[i].active = 0;
            score_gained += 25 * damage;

            if (boss->hp <= 0)
            {
                boss->hp = 0;
                boss->active = 0;
                boss->defeated = 1;
                score_gained += 100;
                break;
            }
        }
    }

    return score_gained;
}

int player_hit_by_boss_attack(const Player *player, const Boss *boss,
                              const BossProjectile projectiles[BOSS_MAX_PROJECTILES])
{
    int i;
    int hitbox_x;
    int hitbox_y;
    int hitbox_width;
    int hitbox_height;

    hitbox_x = player->x + player->width / 5;
    hitbox_y = player->y + player->height / 5;
    hitbox_width = player->width - (player->width * 2) / 5;
    hitbox_height = player->height - (player->height * 2) / 5;

    if (boss->active && rectangles_overlap(hitbox_x, hitbox_y, hitbox_width, hitbox_height,
                                           boss->x, boss->y, boss->width, boss->height))
    {
        return 1;
    }

    for (i = 0; i < BOSS_MAX_PROJECTILES; ++i)
    {
        if (!projectiles[i].active)
        {
            continue;
        }

        if (rectangles_overlap(hitbox_x, hitbox_y, hitbox_width, hitbox_height,
                               projectiles[i].x, projectiles[i].y,
                               projectiles[i].width, projectiles[i].height))
        {
            return 1;
        }
    }

    return 0;
}
