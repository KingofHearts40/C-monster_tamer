#ifndef MOVE_DATA_H
#define MOVE_DATA_H

typedef enum MoveEffect{
    NO_EFFECT,
    SLEEP, 
    POISON,
    CONFUSION
}MoveEffect;

typedef enum MonsterElement{
    NORMAL,
    FIRE,
    WATER,
    GHOST,
    PSYCHIC 
}MonsterElement;

typedef struct Attack{
    char name[20];
    MonsterElement attack_type;
    float power; //0 - 100%
    MoveEffect move_effect;
    float chance_of_move_effect; // 0-100%
}Attack;

typedef enum Attack_Index{
    FIRE_ATT_INDEX,
    WATER_ATT_INDEX,
    NORMAL_ATT_INDEX,
    GHOST_ATT_INDEX,
    PSYCHIC_ATT_INDEX,
    
    ATT_COUNT_INDEX,
    NULL_ATT_INDEX
}Attack_Index;

extern Attack attack_list[ATT_COUNT_INDEX];


void display_attack_effect(Attack_Index atk_index);
void display_attack_type(Attack_Index atk_index);
char * display_attack_name(Attack_Index atk_index);
float display_attack_power(Attack_Index atk_index);
void print_attack_data(Attack_Index atk_index);

#endif