#pragma once
#include "FreeRTOS.h"
#include "task.h"
#define xTaskCreatePinnedToCoreWithCaps(fn,name,stack,arg,prio,handle,core,caps) \
    ((void)(caps), xTaskCreatePinnedToCore(fn,name,stack,arg,prio,handle,core))
#define vTaskDeleteWithCaps(handle) vTaskDelete(handle)