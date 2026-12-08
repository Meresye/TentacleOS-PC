#pragma once

#include "FreeRTOS.h"
#include "semphr.h"
#include "queue.h"

#include <stdlib.h>
#include <string.h>
#include <sched.h>

#define xTaskCreateStaticPinnedToCore(func,name,stack,params,prio,stack_buf,tcb_buf,core) ((void)(core), xTaskCreateStatic(func,name,stack,params,prio,stack_buf,tcb_buf))

#ifdef __cplusplus
extern "C" {
#endif

#define taskYIELD() sched_yield()

#define pvPortMalloc(size)  malloc(size)
#define vPortFree(p)        free(p)

typedef enum { eRunning = 0, eReady, eBlocked, eSuspended, eDeleted, eInvalid } eTaskState;
static inline eTaskState eTaskGetState(TaskHandle_t handle) { return handle ? eReady : eInvalid; }

typedef struct {
    TaskHandle_t xHandle;
    const char *pcTaskName;
    UBaseType_t uxCurrentPriority;
    uint32_t usStackHighWaterMark;
    UBaseType_t xTaskNumber;
} TaskStatus_t;

UBaseType_t uxTaskGetNumberOfTasks(void);
UBaseType_t uxTaskGetSystemState(TaskStatus_t *tasks, UBaseType_t count, uint32_t *run_time);
void        vTaskPrioritySet(TaskHandle_t handle, UBaseType_t prio);
void        vTaskList(char *buffer);
void        vTaskGetRunTimeStats(char *buffer);

#ifdef __cplusplus
}
#endif
