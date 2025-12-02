#include "taskModeFllowControl.h"


TaskHandle_t modeMoveTaskHandle = NULL;
bool OPEN_TASK_MODE_FLLow_CONTROL =  true;

void ModeMove(void *pv) {
  while (OPEN_TASK_MODE_FLLow_CONTROL) {
        vTaskDelay(1000 / portTICK_PERIOD_MS);
  }
}