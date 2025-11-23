#ifndef MAIN_H

#define MAIN_H
#include <Arduino.h>
#include "LiquidCrystal.h"
#include <string.h>
#include <stdio.h>
#include "lcd.h"
#define PIN_BUTTON1     2
#define PIN_BUTTON2     3
#define PIN_BUTTON3     4

#define PIN_BUZZER      12

#define PIN_LCD_RS      5
#define PIN_LCD_RW      6
#define PIN_LCD_EN      7
#define PIN_LCD_D4      8
#define PIN_LCD_D5      9
#define PIN_LCD_D6      10
#define PIN_LCD_D7      11

#define BTN_PAD_VALUE_INC_TIME  4
#define BTN_PAD_VALUE_DEC_TIME  2
#define BTN_PAD_VALUE_ABRT      6
#define BTN_PAD_VALUE_SP        1


typedef enum{
    EVENT_HANDLED,
    EVENT_IGNORED,
    EVENT_TRANSITION
}event_status_t;

//forward decleration 
struct protimer_tag;
struct event_tag;

// function pointer
typedef event_status_t (*protimer_state_t)(struct protimer_tag *const , struct event_tag const *const );



typedef enum{
    NOT_PRESSED,
    BOUNCE,
    PRESSED
}button_state_t;



// signals of the application 
typedef enum{
    INC_TIME,
    DEC_TIME,
    TIME_TICK,
    START_PAUSE,
    ABRT,
// internal activity signals
    ENTRY,
    EXIT
}protimer_signal_t;



// main application structure
typedef struct protimer_tag{
    uint32_t curr_time;
    uint32_t elapsed_time;
    uint32_t pro_time;
    protimer_state_t active_state; // active state is a variable of type funciton pointer
}protimer_t;


//Generic super(event) structure
typedef struct event_tag{
    uint8_t sig;
}event_t;

// for user generated events
typedef struct{
    event_t super;
}protimer_user_event_t;

// for tick event
typedef struct{
    event_t super;
    uint8_t ss;
}protimer_tick_event_t;

void protimer_init(protimer_t *mobj);
event_status_t protimer_state_machine(protimer_t * const mobj, event_t const *const e);

#endif