#include "main.h"

static protimer_t protimer;
void display_init(void);
uint8_t process_button_pad_value(uint8_t btn_pad_value);
static uint32_t current_time = millis();
static protimer_tick_event_t te;
static void protimer_event_dispatcher(protimer_t* const mobj, event_t const *const e);

void setup()
{
  Serial.begin(115200);
  Serial.println("Productive timer application");
  pinMode(PIN_BUTTON1, INPUT);
  pinMode(PIN_BUTTON2, INPUT);
  pinMode(PIN_BUTTON3, INPUT);
  pinMode(PIN_BUZZER, OUTPUT);
  protimer_init(&protimer);
  display_init();
}

void loop()
{
  uint8_t b1, b2, b3, btn_pad_value;
  protimer_user_event_t ue;
  //1. Read the btn pad status
  b1 = digitalRead(PIN_BUTTON1);
  b2 = digitalRead(PIN_BUTTON2);
  b3 = digitalRead(PIN_BUTTON3);

  btn_pad_value = (b1 << 2) | (b2 << 1) | (b3 << 0);
  btn_pad_value = process_button_pad_value(btn_pad_value);

  //2. Make an event
  if(btn_pad_value){
    if(btn_pad_value == BTN_PAD_VALUE_INC_TIME){
      ue.super.sig = INC_TIME;
    }
    else if(btn_pad_value == BTN_PAD_VALUE_DEC_TIME){
      ue.super.sig = DEC_TIME;
    }
    else if(btn_pad_value == BTN_PAD_VALUE_SP){
      ue.super.sig = START_PAUSE;
    }
    else if(btn_pad_value == BTN_PAD_VALUE_ABRT){
      ue.super.sig = ABRT;
    }
    
    //3. send it to event dispatcher
    protimer_event_dispatcher(&protimer, &ue.super);

  }

  //4. dispatch the time tick event for every 100 ms
  if(millis() - current_time >= 100){
    //100 ms has passed
    current_time = millis();
    te.super.sig = TIME_TICK;
    if(++te.ss > 10 ) te.ss = 1;
    protimer_event_dispatcher(&protimer, &te.super);
  }


  
  

  

}

static void protimer_event_dispatcher(protimer_t* const mobj, event_t const *const e){
  event_status_t status;
  protimer_state_t source, target;
  source = mobj->active_state;
  status = protimer_state_machine(mobj, e);
  if(status == EVENT_TRANSITION)
  {
    target = mobj->active_state;
    event_t ee;
    //1. Perform the exit action of the source state
    ee.sig = EXIT;
    mobj->active_state = source;
    protimer_state_machine(mobj, &ee);

    //2. run the entry action of the target state
    ee.sig = ENTRY;
    mobj->active_state = target;
    protimer_state_machine(mobj, &ee);
    
  }
}

uint8_t process_button_pad_value(uint8_t btn_pad_value)
{
  static button_state_t btn_sm_state = NOT_PRESSED;
  static uint32_t curr_time = millis();

  switch(btn_sm_state){
    case NOT_PRESSED:{
      if(btn_pad_value){
        btn_sm_state = BOUNCE;
        curr_time = millis();
      }
      break;
    }
    case BOUNCE:{
      if(millis() - curr_time >50){
        // 50ms has passed
        if(btn_pad_value){
          btn_sm_state = PRESSED;
          return btn_pad_value;
        }
        else{
          btn_sm_state = NOT_PRESSED;
        }
        
      }
     }
     case PRESSED:{
      if(!btn_pad_value){
        btn_sm_state = BOUNCE;
        curr_time = (uint32_t)millis();
      }
      break;
     }
  }
  return 0;
}

void display_init(void){
  lcd_begin(16,2);
  lcd_clear();
  lcd_move_cursor_L_to_R();
  lcd_set_cursor(0, 0);
  lcd_no_auto_scroll();
  lcd_cursor_off();
}