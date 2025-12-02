#ifndef TASK_SENSOR_H
#define TASK_SENSOR_H
    #include <Arduino.h>
    extern TaskHandle_t sensorTaskHandle;
    extern bool OPEN_TASK_SENSOR;
    void SensorTask(void *pv);

    #define PIN_SENSOR_DETECT_LINE_5 21
    #define PIN_SENSSOR_DETECT_LINE_4 34
    #define PIN_SENSOR_DETECT_LINE_3 35
    #define PIN_SENSSOR_DETECT_LINE_2 17
    #define PIN_SENSOR_DETECT_LINE_1 16
    #define PIN_BTN_ON_OFF_AUTO 13
    #define PIN_SENSOR_IR 14
    #define PIN_SENSOR_HC04_TRIG 18
    #define PIN_SENSOR_HC04_ECHO 19 
    enum MODE_BTN{
        AUTO_AROUD, 
        AUTO_ON_AROUD,
        CONTROLLED
    };
    void updateModeButton();
    void printSensorStatus();
    void IRAM_ATTR echo_ISR();
    long readDistanceCM_Timer();
    extern String getSensorStatusJSON();
    extern volatile int LINE_1;
    extern volatile int LINE_2;
    extern volatile int LINE_3;
    extern volatile int LINE_4;
    extern volatile int LINE_5;
    extern volatile int IR_STATE;
    extern volatile long DISTANCE_CM;
    extern MODE_BTN mode;
#endif