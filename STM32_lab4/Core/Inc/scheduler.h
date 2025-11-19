/*
 * scheduler.h
 */

#ifndef INC_SCHEDULER_H_
#define INC_SCHEDULER_H_

#include <stdint.h>
#include <stdlib.h> // Cần thiết cho malloc/free

// Cấu trúc Task cho Linked List
typedef struct sTask{
	void (*pTask)(void);
	uint32_t Delay;     // Delta Delay (Thời gian tương đối)
	uint32_t Period;
	uint8_t RunMe;
	struct sTask *next; // Con trỏ tới Task kế tiếp
} sTask;

// Nguyên mẫu hàm
void SCH_Init(void);
void SCH_Add_Task(void (*pFunction)(void),
						uint32_t DELAY,
						uint32_t PERIOD);
// Hàm O(1) chạy trong ngắt
void SCH_Update(void);
// Hàm Dispatcher chạy trong main loop
void SCH_Dispatch_Tasks(void);
// Hàm xóa Task
void SCH_Delete_Task(sTask *task);
// Hàm Logging/Báo cáo trạng thái
void SCH_Report_Status(void);

#endif /* INC_SCHEDULER_H_ */
