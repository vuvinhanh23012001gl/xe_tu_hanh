#ifndef TASK_WIFI_H
#define TASK_WIFI_H
    #include <Arduino.h>
    extern TaskHandle_t wifiTaskHandle;
    void WifiTask(void *pv);
    extern bool OPEN_TASK_WIFI_CONNECT;
    extern bool connect_wifi;
  
#endif