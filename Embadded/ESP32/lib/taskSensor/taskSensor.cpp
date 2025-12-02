
#include <Arduino.h>
#include "taskSensor.h"
#include "config.h"
#include <ArduinoJson.h> 
TaskHandle_t sensorTaskHandle = NULL;
bool OPEN_TASK_SENSOR = true;
int BTN_ON_OFF_AUTO = 1;


volatile int LINE_1 = 1;
volatile int LINE_2 = 1;
volatile int LINE_3 = 1;
volatile int LINE_4 = 1;
volatile int LINE_5 = 1;
volatile int IR_STATE = 1;
volatile long DISTANCE_CM = 0;
MODE_BTN mode = CONTROLLED;
int count_mode =  0;

// biến để lưu trạng thái cũ
static int old_LINE_1 = -1;
static int old_LINE_2 = -1;
static int old_LINE_3 = -1;
static int old_LINE_4 = -1;
static int old_LINE_5 = -1;
static int old_IR_STATE = -1;
static long old_DISTANCE_CM = -1;
static MODE_BTN old_mode = CONTROLLED;

volatile unsigned long echo_start = 0;
volatile unsigned long echo_end = 0;
volatile bool echo_done = false;

void SensorTask(void *pv) {
      attachInterrupt(digitalPinToInterrupt(PIN_SENSOR_HC04_ECHO), echo_ISR, CHANGE);
      pinMode(PIN_SENSOR_HC04_TRIG, OUTPUT);
      pinMode(PIN_SENSOR_DETECT_LINE_5, INPUT_PULLUP);  // ví dụ nút
      pinMode(PIN_SENSSOR_DETECT_LINE_4, INPUT_PULLUP);
      pinMode(PIN_SENSOR_DETECT_LINE_3, INPUT_PULLUP);  // ví dụ nút
      pinMode(PIN_SENSSOR_DETECT_LINE_2, INPUT_PULLUP);
      pinMode(PIN_SENSOR_DETECT_LINE_1, INPUT_PULLUP);  // ví dụ nút
      pinMode(PIN_BTN_ON_OFF_AUTO, INPUT_PULLUP);  // ví dụ nút
      pinMode(PIN_SENSOR_IR, INPUT_PULLUP);
      pinMode(PIN_SENSOR_HC04_TRIG, OUTPUT);
      pinMode(PIN_SENSOR_HC04_ECHO, INPUT);
      while (OPEN_TASK_SENSOR) {
        updateModeButton();
        DISTANCE_CM = readDistanceCM_Timer();
        LINE_1 = digitalRead(PIN_SENSOR_DETECT_LINE_1);
        LINE_2 = digitalRead(PIN_SENSSOR_DETECT_LINE_2);
        LINE_3 = digitalRead(PIN_SENSOR_DETECT_LINE_3);
        LINE_4 = digitalRead(PIN_SENSSOR_DETECT_LINE_4);
        LINE_5 = digitalRead(PIN_SENSOR_DETECT_LINE_5);
        IR_STATE = digitalRead(PIN_SENSOR_IR);
        //Serial.printf("Distance:%d \n",DISTANCE_CM);
        //printSensorStatus();
        //vTaskDelay(200 / portTICK_PERIOD_MS); 
        vTaskDelay(20 / portTICK_PERIOD_MS); 
      }
}


void updateModeButton() {
    if (digitalRead(PIN_BTN_ON_OFF_AUTO) == LOW) {
        while (digitalRead(PIN_BTN_ON_OFF_AUTO) == LOW) {
            vTaskDelay(20 / portTICK_PERIOD_MS); 
        }
        count_mode++;
        switch (count_mode % 3) {
            case 0:
                mode = CONTROLLED;
                break;
            case 1:
                mode = AUTO_AROUD;
                break;
            case 2:
                mode = AUTO_ON_AROUD;
                break;
        }
    }
}
void printSensorStatus() {
    Serial.print("LINE_1: "); Serial.print(LINE_1);
    Serial.print(" | LINE_2: "); Serial.print(LINE_2);
    Serial.print(" | LINE_3: "); Serial.print(LINE_3);
    Serial.print(" | LINE_4: "); Serial.print(LINE_4);
    Serial.print(" | LINE_5: "); Serial.print(LINE_5);
    Serial.print(" | IR: "); Serial.println(IR_STATE);
}

long readDistanceCM_Timer() {
    echo_done = false;
    digitalWrite(PIN_SENSOR_HC04_TRIG, LOW);
    delayMicroseconds(2);
    digitalWrite(PIN_SENSOR_HC04_TRIG, HIGH);
    delayMicroseconds(10);
    digitalWrite(PIN_SENSOR_HC04_TRIG, LOW);
    // Chờ ECHO hoàn tất, không block lâu
    unsigned long timeout = millis() + 30;
    while (!echo_done && millis() < timeout) {
        vTaskDelay(1 / portTICK_PERIOD_MS); // chỉ delay 1ms cho FreeRTOS
    }

    if (echo_done) {
        long duration = echo_end - echo_start;
        return duration * 0.034 / 2;
    } else {
        return 0;
    }
}

void IRAM_ATTR echo_ISR() {
    if (digitalRead(PIN_SENSOR_HC04_ECHO)) {
        echo_start = micros(); // rising edge
    } else {
        echo_end = micros();   // falling edge
        echo_done = true;
    }
}

String getSensorStatusJSON() {
    // kiểm tra xem có biến nào thay đổi không
    bool changed = false;
    if (LINE_1 != old_LINE_1) changed = true;
    if (LINE_2 != old_LINE_2) changed = true;
    if (LINE_3 != old_LINE_3) changed = true;
    if (LINE_4 != old_LINE_4) changed = true;
    if (LINE_5 != old_LINE_5) changed = true;
    if (IR_STATE != old_IR_STATE) changed = true;
    if (DISTANCE_CM != old_DISTANCE_CM) changed = true;
    if (mode != old_mode) changed = true;

    if (!changed) return ""; // không có biến nào thay đổi -> trả về rỗng

    // cập nhật giá trị cũ
    old_LINE_1 = LINE_1;
    old_LINE_2 = LINE_2;
    old_LINE_3 = LINE_3;
    old_LINE_4 = LINE_4;
    old_LINE_5 = LINE_5;
    old_IR_STATE = IR_STATE;
    old_DISTANCE_CM = DISTANCE_CM;
    old_mode = mode;

    // tạo JSON mới
    StaticJsonDocument<256> doc;
    doc["LINE_1"] = LINE_1;
    doc["LINE_2"] = LINE_2;
    doc["LINE_3"] = LINE_3;
    doc["LINE_4"] = LINE_4;
    doc["LINE_5"] = LINE_5;
    doc["IR_STATE"] = IR_STATE;
    doc["DISTANCE_CM"] = DISTANCE_CM;
    doc["MODE"] = (int)mode;

    String output;
    serializeJson(doc, output);
    return output;
}