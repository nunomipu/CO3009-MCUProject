#include "scheduler.h"
#include "main.h"
#include <stddef.h>

static sTask    SCH_tasks_G[SCH_MAX_TASKS];
static uint8_t  SCH_count = 0;
static uint32_t next_task_id = 1;

static uint32_t get_new_task_id(void) {
    uint32_t id = next_task_id++;
    if (next_task_id == NO_TASK_ID) next_task_id++;
    return id;
}

// chèn task vào danh sách sắp xếp theo relative delay
static uint32_t sch_insert_task(void (*pFunc)(void), uint32_t DELAY, uint32_t PERIOD, uint32_t id) {
    if (SCH_count >= SCH_MAX_TASKS || pFunc == NULL) {
        return NO_TASK_ID;
    }

    uint8_t i = 0;
    // tìm vị trí chèn và trừ dần Delay của các task đứng trước
    while (i < SCH_count && DELAY >= SCH_tasks_G[i].Delay) {
        DELAY -= SCH_tasks_G[i].Delay;
        i++;
    }

    // dịch các phần tử phía sau sang phải 1 ô
    for (uint8_t j = SCH_count; j > i; j--) {
        SCH_tasks_G[j] = SCH_tasks_G[j - 1];
    }

    // nếu không phải chèn ở cuối mảng, cập nhật lại relative Delay của phần tử ngay sau nó
    if (i < SCH_count) {
        SCH_tasks_G[i + 1].Delay -= DELAY;
    }

    // Ghi thông tin task mới tại vị trí i
    SCH_tasks_G[i].pTask  = pFunc;
    SCH_tasks_G[i].Delay  = DELAY;
    SCH_tasks_G[i].Period = PERIOD;
    SCH_tasks_G[i].RunMe  = (DELAY == 0) ? 1 : 0;
    SCH_tasks_G[i].TaskID = id;

    SCH_count++;
    return id;
}

void SCH_Init(void) {
    SCH_count = 0;
    for (uint8_t i = 0; i < SCH_MAX_TASKS; i++) {
        SCH_tasks_G[i].pTask  = NULL;
        SCH_tasks_G[i].Delay  = 0;
        SCH_tasks_G[i].Period = 0;
        SCH_tasks_G[i].RunMe  = 0;
        SCH_tasks_G[i].TaskID = NO_TASK_ID;
    }
}

uint32_t SCH_Add_Task(void (*pFunc)(void), uint32_t DELAY, uint32_t PERIOD) {
    __disable_irq();
    uint32_t id = get_new_task_id();
    uint32_t res = sch_insert_task(pFunc, DELAY, PERIOD, id);
    __enable_irq();
    return res;
}

uint8_t SCH_Delete_Task(uint32_t taskID) {
    if (taskID == NO_TASK_ID || SCH_count == 0) return 0;

    __disable_irq();
    for (uint8_t i = 0; i < SCH_count; i++) {
        if (SCH_tasks_G[i].TaskID == taskID) {
            if (i + 1 < SCH_count) {
                SCH_tasks_G[i + 1].Delay += SCH_tasks_G[i].Delay;
            }
            for (uint8_t j = i; j < SCH_count - 1; j++) {
                SCH_tasks_G[j] = SCH_tasks_G[j + 1];
            }
            SCH_count--;
            SCH_tasks_G[SCH_count].pTask  = NULL;
            SCH_tasks_G[SCH_count].TaskID = NO_TASK_ID;
            __enable_irq();
            return 1;
        }
    }
    __enable_irq();
    return 0;
}

void SCH_Update(void) {
    if (SCH_count == 0) return;
    if (SCH_tasks_G[0].Delay > 0) {
        SCH_tasks_G[0].Delay--;
    }
    if (SCH_tasks_G[0].Delay == 0) {
        SCH_tasks_G[0].RunMe = 1;
    }
}

void SCH_Dispatch_Tasks(void) {
    while (SCH_count > 0 && SCH_tasks_G[0].Delay == 0) {
        __disable_irq();
        sTask current = SCH_tasks_G[0];

        for (uint8_t j = 0; j < SCH_count - 1; j++) {
            SCH_tasks_G[j] = SCH_tasks_G[j + 1];
        }
        SCH_count--;
        SCH_tasks_G[SCH_count].pTask  = NULL;
        SCH_tasks_G[SCH_count].TaskID = NO_TASK_ID;
        __enable_irq();

        if (current.pTask != NULL) {
            current.pTask();
        }

        if (current.Period > 0) {
            __disable_irq();
            sch_insert_task(current.pTask, current.Period, current.Period, current.TaskID);
            __enable_irq();
        }
    }
    // dua CPU vao che do ngu nhe cho den khi co ngat tiep theo
    __WFI();
}
