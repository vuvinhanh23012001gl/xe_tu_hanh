
#ifndef TASK_SATATUS_H
#define TASK_SATATUS_H
    #include <Arduino.h>
    extern TaskHandle_t statusTaskHandle;
    void StatusTask(void *pv);
    extern bool OPEN_TASK_LED_STATUS;
    extern volatile int BUZZ ;
    #define PIN_LED_STATUS_AUTO_AROUND 32
    #define PIN_LED_STATUS_AUTO_ON_THE_ROAD 33
    #define PIN_BUZZ 27 
    
#endif 