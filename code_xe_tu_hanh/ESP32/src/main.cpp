#include <Arduino.h>
#include "config.h"
void setup() {
  Serial.begin(115200);
  pinMode(PIN_LED_BLINK,OUTPUT);
  pinMode(PIN_AN1_MOTOR_A, OUTPUT);
  pinMode(PIN_AN2_MOTOR_A, OUTPUT);
  pinMode(PIN_BN1_MOTOR_B, OUTPUT);
  pinMode(PIN_BN2_MOTOR_B, OUTPUT);
  ledcSetup(PWM_CH_A, PWM_FREQ, PWM_RES);
  ledcSetup(PWM_CH_B, PWM_FREQ, PWM_RES);
  ledcAttachPin(PIN_PWM_MOTOR_A, PWM_CH_A);
  ledcAttachPin(PIN_PWM_MOTOR_B, PWM_CH_B);

  xTaskCreatePinnedToCore(SensorTask, "SensorTask", 4096, NULL, 2, &sensorTaskHandle, 1);
  xTaskCreatePinnedToCore(MotorControlTask, "MotorTask", 3072, NULL, 3, &motorTaskHandle, 1);
  xTaskCreatePinnedToCore(WifiTask, "WifiTask", 4096, NULL, 1, &wifiTaskHandle, 0);
  xTaskCreatePinnedToCore(StatusTask, "StatusTask", 2048, NULL, 1, &statusTaskHandle, 1);
  xTaskCreatePinnedToCore(ModeMove, "ModeMove", 4096, NULL, 1, &modeMoveTaskHandle, 1);
}
void loop() {
    if (connect_wifi){
    digitalWrite(PIN_LED_BLINK,HIGH);
    vTaskDelay(500 / portTICK_PERIOD_MS);
    digitalWrite(PIN_LED_BLINK,LOW);
    vTaskDelay(500 / portTICK_PERIOD_MS);
  }
}

