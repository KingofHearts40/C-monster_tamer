#include "MonsterData.h"

Monster monster_list[MONSTER_KIND_COUNT] = {
    [FIRE_DOG] = {.name = "fire_dog", 
        .base_stats = {[STAT_HP_INDEX] = 100.0f, [STAT_ATK_INDEX] = 100.0f, 
            [STAT_DEF_INDEX] = 100.0f, [STAT_SPD_INDEX] = 100.0f},
        .level = 1,
        .exp =1,
        .monster_element = FIRE, 
        .active_attacks = {NULL_ATT_INDEX, NULL_ATT_INDEX, NULL_ATT_INDEX, NULL_ATT_INDEX},
        .total_moves_available_to_learn = 10,
        .move_to_learn = {[0] = {.level = 1, .atk = FIRE_ATT_INDEX}, [1] = {.level = 5, .atk = WATER_ATT_INDEX},
            [3] = {.level = 6, GHOST_ATT_INDEX}, [4] = {.level = 7, PSYCHIC_ATT_INDEX}, 
            [5] = {.level = 8, NORMAL_ATT_INDEX}, [6] = {.level = 101},
            [7] = {.level = 101}, [8] = {.level = 101}, [9] = {.level = 101}}
    }
};

//prints the monster stats
void print_monster_stats(Monster *m){
    printf("Name: %s \n", m->name);
    printf("level: %d\n", m->level);
    printf("experience: %d\n", m->exp);
    printf(" Monster Stats: HP ATT DEF SPD\n");
    printf("                %.0f %.0f %.0f %.0f\n", 
        m->current_stats[STAT_HP_INDEX], m->current_stats[STAT_ATK_INDEX], 
        m->current_stats[STAT_DEF_INDEX], m->current_stats[STAT_SPD_INDEX]);
    printf(" Monster IV Stats: HP ATT DEF SPD\n");
    printf("                %.0f %.0f %.0f %.0f\n", 
        m->stat_IV[STAT_HP_INDEX], m->stat_IV[STAT_ATK_INDEX], 
        m->stat_IV[STAT_DEF_INDEX], m->stat_IV[STAT_SPD_INDEX]);
    }

//updates all stats based on level, base stat, IV, and EV
void update_stats(Monster * m){
    int minimum_stat;
    float level_fac = (float)m->level/100;

    for(int i = 0; i < STAT_COUNT_INDEX; i++){
        if(i == STAT_HP_INDEX) minimum_stat = 10;
        else minimum_stat = 5;

        m->current_stats[i] = level_fac * (m->base_stats[i] + (m->stat_EV[i]/4) + m->stat_IV[i]) 
        + minimum_stat;
    }  
}

//sets all EV values to 0
void reset_all_EV_values_to_zero(Monster * m){
    for(int i = 0; i < STAT_COUNT_INDEX; i++){
        m->stat_EV[i] = 0;
    }
}

//sets IV values to random numbers 0-31
void initialize_IV_values(Monster * m){
    for(int i = 0; i < STAT_COUNT_INDEX; i++){
        m->stat_IV[i] = random_number_gen(0, 31); //max IV set to 31
    }
}

//sets the current HP to the max available based on stat in the array
void set_current_HP_to_max_available(Monster *m){
    m->active_HP = m->current_stats[STAT_HP_INDEX];    
}

//checks if the monster has an empty move slot, if yes, returns it as a void *
void * find_empty_move_slot(Monster *m){
    for(int i = 0; i < MAX_KNOWN_ATTACKS; i++){
        if(m->active_attacks[i] == NULL_ATT_INDEX) return &m->active_attacks[i];
    }
    return NULL;
}

//checks is a move is known, if yes, returns bool true
bool is_attack_is_known_already(Attack_Index atk, Monster *m){
    for(int i = 0; i < MAX_KNOWN_ATTACKS; i++){
        if(m->active_attacks[i] == atk) return true;
        }
        return false;
    }

void learn_new_move_at_current_level(Monster * m){
    for (int i = 0; i < m->total_moves_available_to_learn; i++){ 
        if(m->move_to_learn[i].level > m->level) break; //level not reached yet, do nothing
        if(m->move_to_learn[i].level == m->level){
            //new move available at the current level, check for empty spot
            Attack_Index atk_to_learn = m->move_to_learn[i].atk;
            Attack_Index * atk = find_empty_move_slot(m);
            //if empty slot found, learn it automatically
            if(atk != NULL){
                 *atk = atk_to_learn;
                  printf("%s learned the move %s!\n", m->name, attack_list[atk_to_learn].name);
            }
            else if(atk == NULL){
                //no available spots, give the player the choice to learn the move
                printf("%s is trying to learn the move %s. %s can only know %d moves.\n", 
                    m->name, attack_list[atk_to_learn].name, m->name, MAX_KNOWN_ATTACKS);
                printf("Do you want %s to forget a move? (Y/N)\n", m->name);
                char choice;
                scanf("%s", &choice);
                //need to finish code here for if player says yes or no
                if(choice == 'Y' || choice == 'y'){
                    //code to give option which move to replace
                }
                else if(choice == 'N' || choice == 'n'){
                    printf("%s did not learn move %s \n", m->name, attack_list[atk_to_learn].name);                    
                }
                else{
                    printf("Choice not recognized, try again");
                    //need to recall this part of the code, consider while loop
                }
            }

        }
    }
}

Monster create_monster(int level, Monster_Type_Index type){
    //printf("Monster struct size is currently %zu bytes", sizeof(Monster));
    Monster monster_to_create;
    monster_to_create = monster_list[type];
    monster_to_create.level = level;
    monster_to_create.exp = cubed(monster_to_create.level);

    reset_all_EV_values_to_zero(&monster_to_create); //new monster, set all EV to zero
    initialize_IV_values(&monster_to_create); //randomly create IVs
    update_stats(&monster_to_create); //calculate new stats from the Base stat/level, EV and IV
    //set active_HP to max HP at current level as the monster is just created
    set_current_HP_to_max_available(&monster_to_create);


    for (int i = 0; i < monster_to_create.total_moves_available_to_learn; i++){
        if(monster_to_create.move_to_learn[i].level <= monster_to_create.level){
            if(!is_attack_is_known_already(monster_to_create.move_to_learn[i].atk, & monster_to_create)){
                //doesn't know the move, learn it
                Attack_Index * atk = find_empty_move_slot(&monster_to_create);
                if(atk != NULL){
                    *atk = monster_to_create.move_to_learn[i].atk;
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
        learn_new_move_at_current_level(m);
        print_monster_stats(m);
    }

}