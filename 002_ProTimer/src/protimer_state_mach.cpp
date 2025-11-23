#include "main.h"

// prototypes of helper functions
static void display_time(uint32_t time);
static void display_message(String s, uint8_t c, uint8_t r);
static void display_clear(void);
static void do_beep(void);

event_status_t protimer_state_handler_IDLE(protimer_t *const mobj, event_t const *const e);
event_status_t protimer_state_handler_TIME_SET(protimer_t *const mobj, event_t const *const e);
event_status_t protimer_state_handler_PAUSE(protimer_t *const mobj, event_t const *const e);
event_status_t protimer_state_handler_COUNT_DOWN(protimer_t *const mobj, event_t const *const e);
event_status_t protimer_state_handler_STAT(protimer_t *const mobj, event_t const *const e);


void protimer_init(protimer_t *mobj)
{
    event_t ee;
    ee.sig = ENTRY;
    mobj->active_state = IDLE;
    mobj->pro_time = 0;
    protimer_state_machine(mobj, &ee);
}

event_status_t protimer_state_machine(protimer_t * const mobj, event_t const *const e)
{
    switch(mobj->active_state){
        case IDLE:{
            return  protimer_state_handler_IDLE(mobj, e);
        }
        case TIME_SET:{
            protimer_state_handler_TIME_SET(mobj, e);
        }
        case PAUSE:{
            protimer_state_handler_PAUSE(mobj, e);
        }
        case COUNTDOWN:{
            protimer_state_handler_COUNT_DOWN(mobj, e);
        }
        case STAT:{
            protimer_state_handler_STAT(mobj, e);
        }
    }
}

event_status_t protimer_state_handler_IDLE(protimer_t *const mobj, event_t const *const e)
{
    switch(e->sig)
    {
        case ENTRY:{
            mobj->curr_time = 0;
            mobj->elapsed_time = 0;
            display_time(0);
            display_message("Set", 0, 0);
            display_message("Time", 0, 1);
            return EVENT_HANDLED;

        }
        case EXIT:{
            display_clear();
            return EVENT_HANDLED;
        }
        case INC_TIME:{
            mobj->curr_time += 60;
            mobj->active_state = TIME_SET;
            return EVENT_TRANSITION;

        }

        case TIME_TICK:{
            if(((protimer_tick_event_t *)(e))->ss == 5 ){
                do_beep();
                return EVENT_HANDLED;
            }
            return EVENT_IGNORED;

        }
        case START_PAUSE:{
            mobj->active_state = STAT;
            return EVENT_TRANSITION;

        }
     
    }// end of switch
    return EVENT_IGNORED;
}

event_status_t protimer_state_handler_TIME_SET(protimer_t *const mobj, event_t const *const e)
{
    switch(e->sig)
    {
        case ENTRY:{
            display_time(mobj->curr_time);
            return EVENT_HANDLED;

        }
        case INC_TIME:{
            mobj->curr_time += 60;
            display_time(mobj->curr_time);
            return EVENT_HANDLED;

        }
        case DEC_TIME:{
            if(mobj->curr_time >= 60){
            mobj->curr_time -= 60;
            return EVENT_IGNORED;
            }
            display_time(mobj->curr_time);
            return EVENT_HANDLED;
        }

        case START_PAUSE:{
            if(mobj->curr_time >= 60)
            {
            mobj->active_state = COUNTDOWN;
            return EVENT_TRANSITION;
            }
            return EVENT_IGNORED;

        }
        case ABRT:{
            mobj->active_state = IDLE;
            return EVENT_TRANSITION;
        }
     
    }// end of switch
    return EVENT_IGNORED;
}
event_status_t protimer_state_handler_PAUSE(protimer_t *const mobj, event_t const *const e)
{
    switch(e->sig)
    {
        case ENTRY:{
            display_message("Paused", 0, 1);
            return EVENT_HANDLED;

        }
        case INC_TIME:{
            mobj->curr_time += 60;
            mobj->active_state = TIME_SET;
            return EVENT_TRANSITION;

        }
        case DEC_TIME:{
            if(mobj->curr_time >= 60)
            {
                mobj->curr_time -= 60;
                mobj->active_state = TIME_SET;
                return EVENT_TRANSITION;
            }
            return EVENT_IGNORED;
        }
        case START_PAUSE:{
            if(mobj->curr_time >= 60)
            {
                mobj->active_state = COUNTDOWN;
                return EVENT_TRANSITION;
            }

        }
        case ABRT:{
            mobj->active_state = IDLE;
            return EVENT_TRANSITION;
        }
     
    }// end of switch
    return EVENT_IGNORED;
}

event_status_t protimer_state_handler_COUNT_DOWN(protimer_t *const mobj, event_t const *const e)
{
    static uint8_t tick_count;
    switch(e->sig)
    {
        case EXIT:{
            mobj->pro_time += mobj->elapsed_time;
            mobj->elapsed_time = 0; 
            return EVENT_HANDLED;
        }

        case TIME_TICK:{
            if(++tick_count == 10)
            {
                tick_count = 0;
                mobj->curr_time -= 1;
                mobj->elapsed_time += 1;
                display_time(mobj->curr_time);
                if(mobj->curr_time == 0){
                    mobj->active_state = IDLE;
                    return EVENT_TRANSITION;
                }
                    return EVENT_HANDLED;
            }

        }
        case START_PAUSE:{
            mobj->active_state = PAUSE;
            return EVENT_TRANSITION;

        }
        case ABRT:{
            mobj->active_state = IDLE;
            return EVENT_TRANSITION;
        }
     
    }// end of switch
    return EVENT_IGNORED;
}
event_status_t protimer_state_handler_STAT(protimer_t *const mobj, event_t const *const e)
{
    static uint8_t tick_count;
    switch(e->sig)
    {
        case ENTRY:{
            display_time(mobj->pro_time);
            display_message("Productive Time",1 ,1);
            return EVENT_HANDLED;
        }
        case EXIT:{
            display_clear();
            return EVENT_HANDLED;
        }

        case TIME_TICK:{
            if(++tick_count == 10 ){
                tick_count = 0;
                mobj->active_state = IDLE;
                return EVENT_TRANSITION;
            }
            return EVENT_IGNORED;

        }
     
    }// end of switch
    return EVENT_IGNORED;
}

void display_time(uint32_t time){
   char buf[7];
   String time_msg;

   uint16_t m = time / 60;
   uint8_t s = time % 60;
   sprintf(buf, "%03d:%02d",m,s);

   time_msg = (String)buf;
   lcd_set_cursor(0, 5);
   lcd_print_string(time_msg);
}

void display_message(String s, uint8_t c, uint8_t r){
    lcd_set_cursor(r, c);
    lcd_print_string(s);
}

void display_clear(void){
    lcd_clear();

}

void do_beep(void){
    tone(PIN_BUZZER, 4000, 25);

}