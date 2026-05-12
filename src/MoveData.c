#include <stdio.h>
#include "MoveData.h"

Attack attack_list[ATT_COUNT_INDEX] ={
    [FIRE_ATT_INDEX] = {.name = "Fire Att", .attack_type = FIRE, .power = 60, .move_effect = NO_EFFECT, 
        .chance_of_move_effect = 0},
    [WATER_ATT_INDEX]={.name = "Water Att", .attack_type = WATER, .power = 70, .move_effect = NO_EFFECT, 
        .chance_of_move_effect = 0},
    [NORMAL_ATT_INDEX]={.name = "Normal Att", .attack_type = NORMAL, .power = 80, .move_effect = NO_EFFECT,
        .chance_of_move_effect = 0},
    [GHOST_ATT_INDEX]={.name = "Ghost Att", .attack_type = GHOST, .power = 80, .move_effect = NO_EFFECT,
        .chance_of_move_effect = 0},
    [PSYCHIC_ATT_INDEX]={.name = "Psychic Att", .attack_type = PSYCHIC, .power = 80, .move_effect = NO_EFFECT,
        .chance_of_move_effect = 0}
    //todo, populate using enum MoveName as index and Attack struct for the stats
};

void display_attack_effect(Attack_Index atk_index){
    char * temp_char;
    switch(attack_list[atk_index].move_effect){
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

void display_attack_type(Attack_Index atk_index){
    char * temp_char;
    switch(attack_list[atk_index].attack_type){
        case NORMAL:
        temp_char = "Normal Type Attack \n";
        break;
        case WATER:
        temp_char = "Water Type Attack \n";
        break;
        case FIRE:
        temp_char = "Fire Type Attack \n";
        break;
        case GHOST:
        temp_char = "Ghost Type Attack \n";
        break;
        case PSYCHIC:
        temp_char = "Psychic Type Attack \n";
        break;
    }

    printf(temp_char);
}

char * display_attack_name(Attack_Index atk_index){
    printf("Attack Name: %s\n", attack_list[atk_index].name);
    return attack_list[atk_index].name;    
}

float display_attack_power(Attack_Index atk_index){
    printf("Attack Power : %f \n", attack_list[atk_index].power);
    return attack_list[atk_index].power;
}

void print_attack_data(Attack_Index atk_index){
    if(atk_index == NULL_ATT_INDEX){
        return;
        //NULL_ATT is empty placeholder for when creature does not know all 4 attacks
    }

    display_attack_name(atk_index);
    display_attack_power(atk_index);
    display_attack_effect(atk_index);
    display_attack_type(atk_index);
    printf("\n");
}
