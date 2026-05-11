#ifndef MATH_FUNC_H
#define MATH_FUNC_H

#include<stdlib.h>

int random_number_gen(int min_num, int max_num){

    return(rand() % (max_num - min_num + 1) + min_num);
}

int cubed(int value){
    return value * value * value;
}

#endif