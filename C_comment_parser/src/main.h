#ifndef MAIN_H
#define MAIN_H

#include <stdint.h>
#include <stdio.h>

typedef enum{
    CHAR_SIG, STAR_SIG, SLASH_SIG
}signal;

typedef enum{
    CODE, SLASH, COMMENT, STAR
}state;

typedef struct{
    signal sig;
    state active_state; 
    uint32_t counter; 
}obj; 

void sm_init(obj *sm);
void state_machine(obj *sm);

#endif