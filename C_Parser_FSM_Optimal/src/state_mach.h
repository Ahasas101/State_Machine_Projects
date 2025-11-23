#ifndef STATE_MACH_H
#define STATE_MACH_H

#include <stdint.h>
class FSM
{
    public:
        typedef void (FSM:: *state)(uint8_t sig); //Within a class, all members are declared before the compiler processes method bodies.
        FSM(state initial) : mystate(initial){};
        virtual ~FSM() {};
        // void init()
        // {
        //     dispatch(0);
        // }
        void dispatch(int sig){
            (this->*mystate) (sig);
        }
    protected:
        void tran(state target){
            mystate = target;
        }
        state mystate;

};

typedef enum{
    CHAR_SIG, 
    STAR_SIG,
    SLASH_SIG
}Signal;

class cparser: public FSM{
    public:
        cparser():FSM((state)&cparser::initial){}
        long getCommentCtr() const {return myCommentCtr;}
    private:
        void initial(uint8_t); // private only restricts who can call them, not where they can be defined
        void code(uint8_t sig);
        void slash(uint8_t sig);
        void comment(uint8_t sig);
        void star(uint8_t sig);
        long myCommentCtr;
};

void cparser::initial(uint8_t)
{
    myCommentCtr = 0;
    tran((state)&cparser::code);
}

void cparser::code(uint8_t sig)
{
    switch(sig){
        case SLASH_SIG:
        tran((state)&cparser::slash);
        break;
    }

}

void cparser::slash(uint8_t sig)
{
    switch(sig){
        case STAR_SIG:
        myCommentCtr += 2;
        tran((state)&cparser::comment);
        break;

        case CHAR_SIG:
        case SLASH_SIG:
            tran((state)&cparser::code);
            break;
    }

}

void cparser::comment(uint8_t sig)
{
    switch(sig){
        case STAR_SIG:
        tran((state)&cparser::star);
        break;

        case CHAR_SIG:
        case SLASH_SIG:
            myCommentCtr++;
            break;
    }

}

void cparser::star(uint8_t sig)
{
    switch(sig){
        case SLASH_SIG:
        myCommentCtr += 2;
        tran((state)&cparser::code);
        break;

        case CHAR_SIG:
        case STAR_SIG:
            myCommentCtr += 2;
            tran((state)&cparser::comment);
            break;
    }

}

#endif