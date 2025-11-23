#include<Arduino.h>
#include "bsp.h"
void BSP_display(String str)
{
    Serial.println(str);
}
void BSP_exit(void)
{
    Serial.println("Bye!!");
}
