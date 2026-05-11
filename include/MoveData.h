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
}MonsterElement;

typedef struct Attack{
    char name[20];
    MonsterElement attack_type;
    float power; //0 - 100%
    MoveEffect move_effect;
    float chance_of_move_effect; // 0-100%
}Attack;

typedef enum AttackName{
    FIRE_ATT,
    WATER_ATT,
    NORMAL_ATT,
    
    ATT_COUNT,
    NULL_ATT
}AttackName;


Attack attack_list[ATT_COUNT] ={
    [FIRE_ATT] = {.name = "Fire Att", .attack_type = FIRE, .power = 60, .move_effect = NO_EFFECT, 
        .chance_of_move_effect = 0},
    [WATER_ATT]={.name = "Water Att", .attack_type = WATER, .power = 60, .move_effect = NO_EFFECT, 
        .chance_of_move_effect = 0}
    //todo, populate using enum MoveName as index and Attack struct for the stats
};

void display_attack_effect(Attack * atk){
    char * temp_char;
    switch(atk->move_effect){
        case NO_EFFECT:
        temp_char ="No effect\n";
        break; 
        case SLEEP:
        temp_char = "Sleep effect\n";
        break;
        case CONFUSION:
        temp_char = "Confusion\n";
        break;
    }

    printf("Special effect: %s", temp_char);    
}

void display_attack_type(Attack *atk){
    char * temp_char;
    switch(atk->attack_type){
        case NORMAL:
        temp_char = "Normal Type Attack \n";
        break;
        case WATER:
        temp_char = "Water Type Attack \n";
        break;
        case FIRE:
        temp_char = "Fire Type Attack \n";
        break;
    }

    printf(temp_char);
}

void print_attack_data(AttackName atk_name){
    if(atk_name == NULL_ATT){
        return;
        //NULL_ATT is empty placeholder for when creature does not know all 4 attacks
    }
    printf("Attack Name: %s\n", attack_list[atk_name].name);
    printf("Attack Power : %f \n", attack_list[atk_name].power);

    display_attack_effect(&attack_list[atk_name]);
    display_attack_type(&attack_list[atk_name]);
}

#endif