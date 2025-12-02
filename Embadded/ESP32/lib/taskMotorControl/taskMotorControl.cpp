#include <Arduino.h>
#include "taskMotorControl.h"
#include "config.h"
#include "taskSensor.h"
#include "taskStatusLedBuzz.h"

TaskHandle_t motorTaskHandle = NULL;
bool OPEN_TASK_MOTOR_CONTROL =  true;
CarDirection direction = STOP;
int SPEED = 1023; 
void line_follow_with_obstacle(int SPEED);
void MotorControlTask(void *pv) {
while (OPEN_TASK_MOTOR_CONTROL) {
    switch (mode)
{
    case AUTO_AROUD:
        if (IR_STATE == 0) {
            int dir = random(1, 4); // 1: backward, 2: backward-left, 3: backward-right
            BUZZ = 1;
            vTaskDelay(200/ portTICK_PERIOD_MS);
            BUZZ = 0;
            switch(dir) {
                case 1: car_backward(700); break;
                case 2: car_backward_left(700); break;
                case 3: car_backward_right(700); break;
            }
            vTaskDelay(random(300, 800) / portTICK_PERIOD_MS); // lùi 0.5-0.8 giây
        }
        else {
            int speed;
            if (DISTANCE_CM < 20) { 
                speed = 600;
                int dir = random(1, 4); // 1: backward, 2: backward-left, 3: backward-right
                switch(dir) {
                    case 1: car_backward(speed); break;
                    case 2: car_backward_left(speed); break;
                    case 3: car_backward_right(speed); break;
                }
                vTaskDelay(random(300, 800) / portTICK_PERIOD_MS);
                car_stop();
                vTaskDelay(100 / portTICK_PERIOD_MS);
            }
            else if (DISTANCE_CM >= 20 && DISTANCE_CM < 100) { 
                speed = 700;
            }
            else if (DISTANCE_CM >= 100 && DISTANCE_CM <= 200) { 
                speed = 800;
            }
            else if (DISTANCE_CM > 200) {
                speed = 1023;
            }
            car_forward(speed);
        }
        break;  // <<==== bắt buộc phải có break ở đây

    case CONTROLLED:
        switch (direction) {
            case FORWARD: car_forward(SPEED);  break;
            case BACKWARD: car_backward(SPEED);  break;
            case FORWARD_LEFT: car_forward_left(SPEED);  break;
            case FORWARD_RIGHT: car_forward_right(SPEED);  break;
            case BACKWARD_LEFT: car_backward_left(SPEED);  break;
            case BACKWARD_RIGHT: car_backward_right(SPEED);  break;
            case STOP: car_stop(); break;
            case NORMAL: vTaskDelay(20 / portTICK_PERIOD_MS); break;
            default: break;
        }
        break;  // <<==== bắt buộc phải có break ở đây

    case AUTO_ON_AROUD:
        line_follow_with_obstacle(SPEED);
        break;

    default:
        break;
}

    

    vTaskDelay(10 / portTICK_PERIOD_MS);
  }
}

void motorA_forward(int speed){
  digitalWrite(PIN_AN1_MOTOR_A, HIGH);
  digitalWrite(PIN_AN2_MOTOR_A, LOW);
  ledcWrite(PWM_CH_A, speed);
}

void motorA_backward(int speed){
  digitalWrite(PIN_AN1_MOTOR_A, LOW);
  digitalWrite(PIN_AN2_MOTOR_A, HIGH);
  ledcWrite(PWM_CH_A, speed);
}

void motorA_stop(){
  ledcWrite(PWM_CH_A, 0);
  digitalWrite(PIN_AN1_MOTOR_A, LOW);
  digitalWrite(PIN_AN2_MOTOR_A, LOW);
}

void motorB_forward(int speed){
  digitalWrite(PIN_BN1_MOTOR_B, HIGH);
  digitalWrite(PIN_BN2_MOTOR_B, LOW);
  ledcWrite(PWM_CH_B, speed*0.74);
}
void motorB_backward(int speed){
  digitalWrite(PIN_BN1_MOTOR_B, LOW);
  digitalWrite(PIN_BN2_MOTOR_B, HIGH);
  ledcWrite(PWM_CH_B, speed*0.74);
}

void motorB_stop(){
  ledcWrite(PWM_CH_B, 0);
  digitalWrite(PIN_BN1_MOTOR_B, LOW);
  digitalWrite(PIN_BN2_MOTOR_B, LOW);
}


void car_stop() {
  motorA_stop();
  motorB_stop();
}

// TIẾN
void car_forward(int speed) {
  motorA_forward(speed);
  motorB_forward(speed);
}

// LÙI
void car_backward(int speed) {
  motorA_backward(speed);
  motorB_backward(speed);
}

// TIẾN TRÁI
void car_forward_left(int speed) {
  motorA_forward(speed * 0.3);   // trái chậm
  motorB_forward(speed);         // phải nhanh
}

// TIẾN PHẢI
void car_forward_right(int speed) {
  motorA_forward(speed);         // trái nhanh
  motorB_forward(speed * 0.3);   // phải chậm
}

// LÙI TRÁI
void car_backward_left(int speed) {
  motorA_backward(speed * 0.3);  // trái chậm
  motorB_backward(speed);        // phải nhanh
}

// LÙI PHẢI
void car_backward_right(int speed) {
  motorA_backward(speed);        // trái nhanh
  motorB_backward(speed * 0.3);  // phải chậm
}
void line_follow_with_obstacle(int SPEED) {
    // --- 1. Kiểm tra vật cản trước ---
    // IR_STATE = 0 → có vật cản
    if (IR_STATE == 0 || DISTANCE_CM < 10) {
            BUZZ = 1;
            vTaskDelay(200/ portTICK_PERIOD_MS);
            BUZZ = 0;
        car_stop();
        return;
    }

    // --- 2. Kiểm tra vị trí line ---
    // LINE_1..LINE_5 = 0 → có vạch
    if (LINE_3 == 0) {
        // Line giữa → đi thẳng
        car_forward(SPEED);
    } 
    else if (LINE_2 == 0) {
        // Line lệch phải 1 → tiến phải nhẹ
        car_forward_right(SPEED * 0.6);  // giảm tốc bên phải
    } 
    else if (LINE_1 == 0) {
        // Line lệch phải 2 → tiến phải mạnh
        car_forward_right(SPEED);  
    } 
    else if (LINE_4 == 0) {
        // Line lệch trái 1 → tiến trái nhẹ
        car_forward_left(SPEED * 0.6);  // giảm tốc bên trái
    } 
    else if (LINE_5 == 0) {
        // Line lệch trái 2 → tiến trái mạnh
        car_forward_left(SPEED);  
    } 
    else {
        // Không thấy vạch → dừng xe
        car_stop();
    }

    // --- 3. Tùy chọn: giảm tốc nếu vật cản gần ---
    if (DISTANCE_CM >= 10 && DISTANCE_CM < 20) {
        // Vật cản gần → giảm 50% tốc độ
        SPEED = SPEED * 0.5;
    }
}
