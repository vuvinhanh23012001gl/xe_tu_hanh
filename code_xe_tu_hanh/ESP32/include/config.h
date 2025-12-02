#ifndef CONFIG_H
#define CONFIG_H
    #include <Arduino.h>
    #include "taskMotorControl.h"
    #include "taskSensor.h"
    #include "taskStatusLedBuzz.h"
    #include "taskWifiConect.h"
    #include "taskModeFllowControl.h"
    
    #define PIN_PWM_MOTOR_A 4 
    #define PIN_PWM_MOTOR_B 5
    #define PIN_LED_BLINK 2




    extern TaskHandle_t motorTaskHandle;
    extern TaskHandle_t sensorTaskHandle;
    extern TaskHandle_t statusTaskHandle;
    extern TaskHandle_t wifiTaskHandle;
    
    extern bool OPEN_TASK_MOTOR_CONTROL;
    extern bool OPEN_TASK_SENSOR;
    extern bool OPEN_TASK_LED_STATUS ;
    extern bool OPEN_TASK_WIFI_CONNECT ;


#endif
