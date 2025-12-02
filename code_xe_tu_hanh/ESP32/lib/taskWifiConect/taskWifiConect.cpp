#include <Arduino.h>
#include <WiFi.h>
#include <WebSocketsClient.h>
#include "taskSensor.h"
#include <ArduinoJson.h>
#include "taskMotorControl.h"
TaskHandle_t wifiTaskHandle = NULL;
bool OPEN_TASK_WIFI_CONNECT = true;
bool connect_wifi = false;

const char *ssid = "Không Có WiFi";
const char *password = "12345679";
const char *ip_server = "192.168.0.101";
const int port_server = 5001;

WebSocketsClient webSocket;
void status_mode(uint8_t * payload, size_t length);
void driver_control(uint8_t * payload, size_t length);
void webSocketEvent(WStype_t type, uint8_t * payload, size_t length) {
    switch(type) {
        case WStype_CONNECTED:
            Serial.println("Connected to server");
            break;
        case WStype_TEXT:
            Serial.printf("Message from server: %s\n", payload);
            status_mode(payload, length);
            driver_control(payload, length);
            break;
        case WStype_DISCONNECTED:
            Serial.println("Disconnected!");
            break;
    }
}

void WifiTask(void *pv) {
    WiFi.begin(ssid, password);
    Serial.print("Connecting to WiFi");
    while (WiFi.status() != WL_CONNECTED) {
        vTaskDelay(500 / portTICK_PERIOD_MS);
        Serial.print(".");
    }
    Serial.println("\nWiFi connected");
    connect_wifi = true;
    webSocket.begin(ip_server,port_server, "/"); // IP + Port
    webSocket.onEvent(webSocketEvent);
    vTaskDelay(100 / portTICK_PERIOD_MS);

    while (OPEN_TASK_WIFI_CONNECT) {
        webSocket.loop(); 
        if(connect_wifi && webSocket.isConnected()) {
            String data_send =  getSensorStatusJSON();
            if (data_send.length() > 0){
                webSocket.sendTXT(data_send);
                vTaskDelay(300 / portTICK_PERIOD_MS);
                }
            vTaskDelay(10 / portTICK_PERIOD_MS);
        }
        vTaskDelay(10 / portTICK_PERIOD_MS); // tránh spam loop quá nhanh
    }
}
void status_mode(uint8_t * payload, size_t length) {
            StaticJsonDocument<256> doc;
            DeserializationError error = deserializeJson(doc, payload);
            if (error) {
                Serial.println("❌ JSON parse error!");
                return;
            }
            const char* mode_client_choose = doc["MODE"];
            if (mode_client_choose != NULL) {
                Serial.print("➡ MODE received: ");
                Serial.println(mode_client_choose);
                if (strcmp(mode_client_choose, "aroud") == 0) {
                     mode = AUTO_AROUD;
                }
                else if (strcmp(mode_client_choose, "on-aroud") == 0) {
                    mode = AUTO_ON_AROUD;
                }
                else if (strcmp(mode_client_choose, "control") == 0) {
                    mode = CONTROLLED;
                }
            }
}

void driver_control(uint8_t * payload, size_t length) {
    StaticJsonDocument<256> doc;
    DeserializationError error = deserializeJson(doc, payload);

    if (error) {
        Serial.println("❌ JSON parse error!");
        return;
    }

    const char* cmd = doc["CMD"];
    int state = doc["STATE"];  // 0 hoặc 1

    if (cmd != NULL) {
        if (strcmp(cmd, "up") == 0) {
            if (state == 1) direction = FORWARD;
            else direction = STOP;
        }
        else if (strcmp(cmd, "down") == 0) {
            if (state == 1) direction = BACKWARD;
            else direction = STOP;
        }
        else if (strcmp(cmd, "left") == 0) {
            if (state == 1) direction = FORWARD_RIGHT;
            else direction = STOP;
        }  
        else if (strcmp(cmd, "right") == 0) {
            if (state == 1) direction =FORWARD_LEFT ;
            else direction = STOP;
        }

        // 🔹 In ra debug
        Serial.print("➡ CMD received: ");
        Serial.print(cmd);
        Serial.print(", STATE: ");
        Serial.print(state);
        Serial.print(" → direction: ");
        switch(direction) {
            case STOP: Serial.println("STOP"); break;
            case FORWARD: Serial.println("FORWARD"); break;
            case BACKWARD: Serial.println("BACKWARD"); break;
            case FORWARD_LEFT: Serial.println("FORWARD_LEFT"); break;
            case FORWARD_RIGHT: Serial.println("FORWARD_RIGHT"); break;
        }
    }
}

