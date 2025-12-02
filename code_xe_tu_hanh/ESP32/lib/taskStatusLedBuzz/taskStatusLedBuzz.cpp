#include <Arduino.h>
#include "taskStatusLedBuzz.h"
#include "config.h"
#include "taskSensor.h"

TaskHandle_t statusTaskHandle = NULL;
bool OPEN_TASK_LED_STATUS =  true;

volatile int LED_RED = 0;
volatile int LED_YELLOW = 0;
volatile int BUZZ = 0;

void StatusTask(void *pv) {
  pinMode(PIN_BUZZ,OUTPUT);
  pinMode(PIN_LED_STATUS_AUTO_AROUND,OUTPUT);
  pinMode(PIN_LED_STATUS_AUTO_ON_THE_ROAD,OUTPUT);
  digitalWrite(PIN_LED_STATUS_AUTO_AROUND, LOW);
  digitalWrite(PIN_LED_STATUS_AUTO_ON_THE_ROAD, LOW);
  digitalWrite(PIN_BUZZ, LOW);
  while (OPEN_TASK_LED_STATUS) {
        if (mode == AUTO_AROUD) {
            LED_RED = 1;
            LED_YELLOW = 0;
       
        }
        else if (mode == AUTO_ON_AROUD) {
            LED_RED = 0;
            LED_YELLOW = 1;
        }
          else if (mode == CONTROLLED)  {
            LED_RED = 1;
            LED_YELLOW = 1;
        }
        digitalWrite(PIN_LED_STATUS_AUTO_AROUND, LED_RED ? HIGH : LOW);
        digitalWrite(PIN_LED_STATUS_AUTO_ON_THE_ROAD, LED_YELLOW ? HIGH : LOW);
        digitalWrite(PIN_BUZZ, BUZZ ? HIGH : LOW);
        vTaskDelay(100 / portTICK_PERIOD_MS);
  }
}
