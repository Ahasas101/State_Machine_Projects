#include <Arduino.h>
#include "state_mach.h"

char code[] = "bcdef/*hello*/ghijklmno/*hi*Iam*/";
void dispatcher(char k);
//FSM state_mach;
cparser cparser4;
uint8_t i = 0;

void setup() {
  Serial.begin(9600);
  Serial.println("Hello");
  }

void loop() {
  if(code[i] != '\0')
  {
    dispatcher(code[i]);
    i++;
  }
  else 
  {
    Serial.println("Finished!");
    Serial.println(cparser4.getCommentCtr());
    while(1)
    {

    }
  }

}

void dispatcher(char k)
{
    uint8_t sig;
  if(k == '/')
  {
    sig = SLASH_SIG;
  }
  else if(k == '*')
  {
    sig = STAR_SIG;
  }
  else
  {
    sig = CHAR_SIG;
  }
  cparser4.dispatch(sig);
}