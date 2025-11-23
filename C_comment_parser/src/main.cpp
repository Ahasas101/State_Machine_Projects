#include <Arduino.h>
#include "main.h"
char code[] = "bcdef/*hello*/ghijklmno/*hi*Iam*/";
uint8_t i = 0;
void dispatcher(obj *sm, char k);

obj sm;

void setup() {
  Serial.begin(9600);
  sm_init(&sm);
}

void loop() {
  char k = code[i];
  if(k != '\0')
  {
   dispatcher(&sm,k);
   i++;
  }
  else
  {
  Serial.println("Finished");
  Serial.println(sm.counter);
  while(1);
  }

  
}

void dispatcher(obj *sm, char k)
{
  if(k == '/')
  {
    sm->sig = SLASH_SIG;
  }
  else if(k == '*')
  {
    sm->sig = STAR_SIG;
  }
  else
  {
    sm->sig = CHAR_SIG;
  }
  state_machine(sm);
}


