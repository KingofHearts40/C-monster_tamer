#ifndef MONSTER_DATA_H
#define MONSTER_DATA_H

#include <stdio.h>

#include "MoveData.h"
#include "MathFunc.h"

typedef enum MonsterType{ 
    FIRE_DOG,
    WATER_CAT,
    
    MONSTER_KIND_COUNT
}MonsterType;

typedef enum STAT_TYPE{
    STAT_HP,
    STAT_ATK,
    STAT_DEF,
    STAT_SPD,

    STAT_COUNT
}STAT_TYPE;

typedef struct move_learned_list{
    int level;
    AttackName atk;
}move_learned_list;

typedef struct Monster{
    char name[20];
    float base_stats[STAT_COUNT]; //constant for each monster, should not be modified
    float current_stats[STAT_COUNT]; //calculated from level, base stats, EV and IV
    float stat_IV[STAT_COUNT]; //randomly generated once on monster creation
    float stat_EV[STAT_COUNT]; //earned over time, will need to define a max per stat
    int level;
    int exp;
    float active_HP; //current_stats[STAT_H]P will be the max at the current level. active_HP will be used for
    //HP during the game, it will fluctuate with attack damage and with healing.
    MonsterType monster_type;
    MonsterElement monster_element;
    AttackName active_attacks[4];
    int number_moves_available;
    move_learned_list move_to_learn[30];
}Monster;

Monster monster_list[MONSTER_KIND_COUNT] = {
    [FIRE_DOG] = {.name = "fire_dog", 
        .base_stats = {[STAT_HP] = 100.0f, [STAT_ATK] = 100.0f, [STAT_DEF] = 100.0f, [STAT_SPD] = 100.0f},
        .level = 1,
        .exp =1,
        .monster_element = FIRE, 
        .active_attacks = {NULL_ATT, NULL_ATT, NULL_ATT, NULL_ATT},
        .number_moves_available = 10,
        .move_to_learn = {[0] = {.level = 1, .atk = FIRE_ATT}, [1] = {.level = 5, .atk = WATER_ATT},
            [3] = {.level = 101}, [4] = {.level = 101}, [5] = {.level = 101}, [6] = {.level = 101},
            [7] = {.level = 101}, [8] = {.level = 101}, [9] = {.level = 101}}
    }
};

void print_monster_stats(Monster *m){
    printf("Name: %s \n", m->name);
    printf("level: %d\n", m->level);
    printf("experience: %d\n", m->exp);
    printf(" Monster Stats: HP ATT DEF SPD\n");
    printf("                %.0f %.0f %.0f %.0f\n", m->current_stats[STAT_HP], m->current_stats[STAT_ATK], 
        m->current_stats[STAT_DEF], m->current_stats[STAT_SPD]);
    printf(" Monster IV Stats: HP ATT DEF SPD\n");
    printf("                %.0f %.0f %.0f %.0f\n", m->stat_IV[STAT_HP], m->stat_IV[STAT_ATK], 
        m->stat_IV[STAT_DEF], m->stat_IV[STAT_SPD]);
    }

void update_stats(Monster * m){
    int minimum_stat;
    float level_fac =  (float)m->level/100;

    for(int i = 0; i < STAT_COUNT; i++){
        if(i == STAT_HP) minimum_stat = 10;
        else minimum_stat = 5;

        m->current_stats[i] = level_fac * (m->base_stats[i] + (m->stat_EV[i]/4) + m->stat_IV[i]) 
        + minimum_stat;
    }  
}

Monster create_monster(int level, MonsterType type){
    //printf("Monster struct size is currently %zu bytes", sizeof(Monster));
    Monster monster_to_create;
    monster_to_create = monster_list[type];
    monster_to_create.level = level;
    monster_to_create.exp = cubed(monster_to_create.level);
    
    //first initialize the EVs and IVs
    for(int i = 0; i < STAT_COUNT; i++){
        monster_to_create.stat_EV[i] = 0; //set all EVs to 0 when creating a new monster
        monster_to_create.stat_IV[i] = random_number_gen(0, 31); //max IV set to 31
    }

    //then calculate the current stats from them and the base stats
    update_stats(&monster_to_create);

    //set active_HP to max HP at current level as the monster is just created
    monster_to_create.active_HP = monster_to_create.current_stats[STAT_HP];

    for(int i = 0; i < monster_to_create.number_moves_available; i++){
        if(monster_to_create.move_to_learn[i].level <= level){
            for(int j = 0; j < 3; j++){
                if(monster_to_create.active_attacks[j] == monster_to_create.move_to_learn[i].atk){
                    //monster already knows this move
                    break;
                }
                else if(monster_to_create.active_attacks[j] == NULL_ATT){
                    //found empty attack spot, monster should learn the move
                    monster_to_create.active_attacks[j] = monster_to_create.move_to_learn[i].atk;
                    //need to end this loop now
                    break;
                }
            }
        }
    }

    print_monster_stats(&monster_to_create);

    return monster_to_create;
    
}

void gain_exp(Monster *m, int exp_pts){
    m->exp += exp_pts;
    //max level is 100
    if(m->exp > cubed(100)) m->exp = cubed(100);
}

void level_up(Monster * m){
    //use the formula level = experience^3
    while(m->exp > (m->level * m->level *m->level)){
        m->level++;
        printf("%s have leveled up to level %d!\n", m->name, m->level); 
        update_stats(m);
        print_monster_stats(m);
    }

}

#endif