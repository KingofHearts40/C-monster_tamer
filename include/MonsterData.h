#ifndef MONSTER_DATA_H
#define MONSTER_DATA_H

#define MAX_KNOWN_ATTACKS 4

#include <stdio.h>
#include <stdbool.h>

#include "MoveData.h"
#include "MathFunc.h"

typedef enum Monster_Type_Index{ 
    FIRE_DOG,
    WATER_CAT,
    
    MONSTER_KIND_COUNT
}Monster_Type_Index;

typedef enum Stat_Type_Index{
    STAT_HP_INDEX,
    STAT_ATK_INDEX,
    STAT_DEF_INDEX,
    STAT_SPD_INDEX,

    STAT_COUNT_INDEX
}Stat_Type_Index;

typedef struct move_learned_list{
    int level;
    Attack_Index atk;
}move_learned_list;

typedef struct Monster{
    char name[20];
    float base_stats[STAT_COUNT_INDEX]; //constant for each monster, should not be modified
    float current_stats[STAT_COUNT_INDEX]; //calculated from level, base stats, EV and IV
    float stat_IV[STAT_COUNT_INDEX]; //randomly generated once on monster creation
    float stat_EV[STAT_COUNT_INDEX]; //earned over time, will need to define a max per stat
    int level;
    int exp;
    float active_HP; //current_stats[STAT_H]P will be the max at the current level. active_HP will be used for
    //HP during the game, it will fluctuate with attack damage and with healing.
    Monster_Type_Index monster_type;
    MonsterElement monster_element;
    Attack_Index active_attacks[4];
    int total_moves_available_to_learn;
    move_learned_list move_to_learn[30];
}Monster;

extern Monster monster_list[MONSTER_KIND_COUNT];

//self explanatory
void print_monster_stats(Monster *m);
//updates all stats based on level, base stat, IV, and EV
void update_stats(Monster * m);
//sets all EV values to 0
void reset_all_EV_values_to_zero(Monster * m);
//sets IV values to random numbers 0-31
void initialize_IV_values(Monster * m);
//sets the current HP to the max available based on stat in the array
void set_current_HP_to_max_available(Monster *m);
//checks if the monster has an empty move slot, if yes, returns it as a void *
void * find_empty_move_slot(Monster *m);
//checks is a move is known, if yes, returns bool true
bool is_attack_is_known_already(Attack_Index atk, Monster *m);
void learn_new_move_at_current_level(Monster * m);
Monster create_monster(int level, Monster_Type_Index type);
void gain_exp(Monster *m, int exp_pts);
void level_up(Monster * m);

#endif