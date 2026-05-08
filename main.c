#include<stdio.h>

typedef enum MonsterKind{ 
    DOG,
    CAT,
    
    MONSTER_KIND_COUNT
}MonsterType;

typedef enum MonsterElement{
    NORMAL,
    FIRE,
    WATER, 
}MonsterElement;

typedef enum MoveEffect{
    NONE,
    SLEEP, 
    POISON,
    CONFUSION
}MoveEffect;

typedef struct Attack{
    char name[20];
    MonsterElement attack_type;
    float power; //0 - 100%
    MoveEffect move_effect;
    float chance_of_move_effect; // 0-100%
}Attack;

typedef enum AttackName{
    NONE,
    FIRE_ATT,
    WATER_ATT,
    NORMAL_ATT,
    
    ATT_COUNT
}AttackName;

typedef struct Monster{
    char name[20];
    int HP;
    int ATK;
    int DEF;
    int SPD;
    int level;
    int exp;
    MonsterType monster_type;
    MonsterElement monster_element;
    AttackName active_attacks[4];
}Monster;

Monster monster_list[MONSTER_KIND_COUNT] = {
    [DOG] = {.name = "dog", .HP = 100, .ATK = 20, .DEF = 16, .SPD = 20, .level = 1, 
    .exp = 1, .monster_type = DOG, . monster_element = FIRE, .active_attacks = {0}}
};

Attack attack_list[ATT_COUNT] ={
    //todo, populate using enum MoveName as index and Attack struct for the stats
};


void gain_exp(Monster *m, int exp_pts);
void level_up(Monster * m);


int main(){
    Monster d = monster_list[DOG];
    int exp;

    printf("Enter the amount of experience to give %s\n", d.name);
    scanf("%d", &exp);

    gain_exp(&d, exp);
    level_up(&d);   


    return 0;
}

void gain_exp(Monster *m, int exp_pts){
    m->exp += exp_pts;
}

void level_up(Monster * m){
    //use the formula level = experience^3
    while(m->exp > (m->level * m->level *m->level)){
        m->level++;
        printf("%s have leveled up to level %d !", m->name, m->level); 
        //code to update the other stats of the monster being leveled up
        //code to check if can learn a new move at the new level       
    }

}