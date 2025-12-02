#ifndef TASK_MOTOR_H
#define TASK_MOTOR_H
    #include <Arduino.h>
    enum CarDirection {
        NORMAL,
        STOP,
        FORWARD,
        BACKWARD,
        FORWARD_LEFT,
        FORWARD_RIGHT,
        BACKWARD_LEFT,
        BACKWARD_RIGHT
    };
    void MotorControlTask(void *pv);
    extern bool OPEN_TASK_MOTOR_CONTROL;
    extern TaskHandle_t motorTaskHandle;
    extern CarDirection direction;
    #define PWM_FREQ     20000      // 20kHz tránh nghe tiếng rít
    #define PWM_RES      10         // 10-bit (0–1023)
    #define PWM_CH_A     0
    #define PWM_CH_B     1

    #define PIN_BN1_MOTOR_B 25
    #define PIN_BN2_MOTOR_B 26
    #define PIN_AN1_MOTOR_A 22
    #define PIN_AN2_MOTOR_A 23

    void motorA_forward(int speed);
    void motorA_backward(int speed);
    void motorA_stop();
    void motorB_forward(int speed);
    void motorB_backward(int speed);
    void motorB_stop();

    void car_stop();
    void car_forward(int speed);
    void car_backward(int speed);
    void car_forward_left(int speed);
    void car_forward_right(int speed);
    void car_backward_left(int speed);
    void car_backward_right(int speed);
    

#endif