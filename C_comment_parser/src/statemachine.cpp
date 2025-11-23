#include "main.h"
// You have to use 3 functions, init, dispatch and trans
//bj *sm;

void trans(state st, obj*sm);
void CodeStateHandler(obj *sm);
void SlashStateHandler(obj *sm);
void StarStateHandler(obj *sm);
void CommentStateHandler(obj *sm);


void sm_init(obj *sm)
{
    sm->counter = 0;
    sm->sig = CHAR_SIG;
    trans(CODE, sm);
}

void trans(state st, obj*sm)
{
    sm->active_state = st;
}

void state_machine(obj *sm)
{
    switch(sm->active_state)
    {
        case CODE:
            CodeStateHandler(sm);
        break;

        case SLASH:
            SlashStateHandler(sm);
        break;

        case COMMENT:
            CommentStateHandler(sm);
        break;

        case STAR:
            StarStateHandler(sm);
        break;
    }
}

void CodeStateHandler(obj *sm)
{
    switch (sm->sig)
    {
    case SLASH_SIG:
        trans(SLASH, sm);
    break;
    }

    

}
void SlashStateHandler(obj *sm)
{
    switch (sm->sig)
    {
    case SLASH_SIG:
        trans(CODE, sm);
    break;
    case CHAR_SIG:
        trans(CODE, sm);
    break;
    case STAR_SIG:
        sm->counter += 2;
        trans(COMMENT, sm);
    break;
    }

}
void CommentStateHandler(obj *sm)
{
    switch (sm->sig)
    {
    case SLASH_SIG:
        sm->counter++;
        trans(COMMENT, sm);
    break;
    case CHAR_SIG:
        sm->counter++;
        trans(COMMENT, sm);
    break;
    case STAR_SIG:
        trans(STAR, sm);
    break;
    }
}
void StarStateHandler(obj *sm)
{
    switch (sm->sig)
    {
    case SLASH_SIG:
        sm->counter += 2;
        trans(CODE, sm);
    break;
    case CHAR_SIG:
        sm->counter += 2;
        trans(COMMENT, sm);
    break;
    case STAR_SIG:
        sm->counter++;
        trans(STAR, sm);
    break;
    }

}

