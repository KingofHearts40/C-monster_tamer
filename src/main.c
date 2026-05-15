#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#include "MoveData.h"
#include "MonsterData.h"

int main(){

    //printf("size of Monster Struct %zu", sizeof(Monster));

    srand(time(NULL));

    Monster new_mon = create_monster(random_number_gen(1, 1), FIRE_DOG);
    printf("how much experience to give to your new monster?\n");
    int exp;
    scanf("%d", &exp);

    gain_exp(&new_mon, exp);
    level_up(&new_mon);

    for(int i = 0; i < MAX_KNOWN_ATTACKS; i++){
            print_attack_data(new_mon.active_attacks[i]);
    }

    print_monster_stats(&new_mon);

    return 0;
}

