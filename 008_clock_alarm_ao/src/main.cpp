#include <Arduino.h>
#include "qpn.h"
#include "qepn.h"
#include "ClockAlarm_SM.h"
#include "button_SM.h"
#include "lcd.h"
#include "main.h"

Q_DEFINE_THIS_FILE;

static QEvt ClockAlarmQueue[5];
static QEvt ButtonQueue[5];

QActiveCB const QF_active[] = {
  { (QActive*)0 ,(QEvt*)0, 0},
{(QActive*)AO_ClockAlarm, (QEvt*)ClockAlarmQueue, Q_DIM(ClockAlarmQueue)},
{(QActive*)AO_Button, (QEvt*)ButtonQueue, Q_DIM(ButtonQueue)}
};




static void systick_init(void);
void display_init(void);
void attach_button_interrupts(void);
 


void setup() {
Serial.begin(9600);
display_init();
attach_button_interrupts();
Clock_Alarm_ctor();
Button_ctor();
QF_init(Q_DIM(QF_active));

}

void loop() {
QF_run();
  
}



static void systick_init(void)
{
  TCCR1A = TCCR1A_CTC_MODE;                  // CTC mode
  TCCR1B = (TCCR1B_CTC_MODE |TCCR1B_PRESCALER_1);          
  TIMSK1 |= B00000010;         // Interrupt enable for OCR1A compare match
  OCR1A = TIMER1_OC_MATCH_VALUE;             // for config_tick_per_second
}


void display_init(void){
  lcd_begin(16,2);
  lcd_clear();
  lcd_move_cursor_L_to_R();
  lcd_set_cursor(0, 0);
  lcd_no_auto_scroll();
  lcd_cursor_off();
}

Q_NORETURN Q_onAssert	(	char_t const Q_ROM *const 	module, int_t const 	location )	
{
  Serial.println("Assertion Failure!!");
  Serial.println((String)module);
  Serial.println(location);
  while(1);
}

void SET_handler(void)
{ 
  QF_INT_DISABLE();
  if(flag_report_button_press){
    flag_report_button_press = false;
    QActive_armX(AO_Button, 0, MS_TO_TICKS(50), 0U);
  }
  QF_INT_ENABLE();

}

void OK_handler(void)
{
 QF_INT_DISABLE();
  if(flag_report_button_press){
    flag_report_button_press = false;
    QActive_armX(AO_Button, 0, MS_TO_TICKS(50), 0U);
  }
  QF_INT_ENABLE();
  
}

void attach_button_interrupts(void)
{
  attachInterrupt(digitalPinToInterrupt(PIN_BUTTON1), SET_handler, RISING);
  attachInterrupt(digitalPinToInterrupt(PIN_BUTTON2), OK_handler, RISING);
}

void QF_onStartup(){
  systick_init();
}

void QV_onIdle(void)
{
  QV_CPU_SLEEP();
}

