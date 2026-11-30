#ifndef INC_SCHEDULER_H_
#define INC_SCHEDULER_H_

#include <stdint.h>

#define SCH_MAX_TASKS 20
#define NO_TASK_ID    0

typedef struct {
    void (*pTask)(void); // Con trỏ hàm tác vụ
    uint32_t Delay;      // Số ticks trễ TƯƠNG ĐỐI so với task đứng trước
    uint32_t Period;     // Chu kỳ lặp (ticks), 0 = one-shot task
    uint8_t  RunMe;      // Cờ báo hiệu đã đến lúc thực thi
    uint32_t TaskID;     // ID định danh của task
} sTask;

void     SCH_Init(void);
uint32_t SCH_Add_Task(void (*pFunc)(void), uint32_t DELAY, uint32_t PERIOD);
uint8_t  SCH_Delete_Task(uint32_t taskID);
void     SCH_Update(void);         // Gọi trong ngắt Timer (O(1))
void     SCH_Dispatch_Tasks(void); // Gọi trong while(1)

#endif /* INC_SCHEDULER_H_ */
