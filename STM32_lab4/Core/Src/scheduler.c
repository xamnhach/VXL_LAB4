/*
 * scheduler.c
 */
#include "scheduler.h"
#include <stdio.h> // Cần thiết cho printf (SCH_Report_Status)

static sTask *SCH_head = NULL;

void SCH_Init(void) {
    SCH_head = NULL;
}

// Thêm task vào danh sách SẮP XẾP theo thời gian chạy (Delta Timing) - O(n)
void SCH_Add_Task(void (*pFunction)(void), uint32_t DELAY, uint32_t PERIOD) {
    sTask *newTask = (sTask *)malloc(sizeof(sTask));
    if (newTask == NULL) return;

    newTask->pTask = pFunction;
    newTask->Period = PERIOD;
    newTask->RunMe = 0;
    newTask->next = NULL;

    if (SCH_head == NULL) { // Nếu danh sách rỗng
        newTask->Delay = DELAY;
        SCH_head = newTask;
        return;
    }

    sTask *current = SCH_head;
    sTask *previous = NULL;

    // Tìm điểm chèn và tính Delta Delay cho Task mới
    while (current != NULL && DELAY >= current->Delay) {
        DELAY -= current->Delay;
        previous = current;
        current = current->next;
    }

    newTask->Delay = DELAY;

    if (previous == NULL) { // Chèn vào đầu danh sách
        newTask->next = SCH_head;
        // Giảm delay của task cũ vì task mới chạy trước nó
        SCH_head->Delay -= newTask->Delay;
        SCH_head = newTask;
    } else { // Chèn vào giữa hoặc cuối
        newTask->next = current;
        previous->next = newTask;
        // Nếu chèn vào giữa, giảm delay của task ngay sau task mới
        if (current != NULL) current->Delay -= newTask->Delay;
    }
}

// Hàm này chạy trong Ngắt (ISR) -> Độ phức tạp O(1)
void SCH_Update(void) {
    if (SCH_head == NULL) return;

    // Chỉ giảm Delay của Task đầu tiên (Task sắp chạy nhất)
    if (SCH_head->Delay > 0) {
        SCH_head->Delay--;
    }

    // Nếu Delay về 0, đánh dấu Task sẵn sàng chạy
    if (SCH_head->Delay == 0) {
        SCH_head->RunMe++;
    }
}

void SCH_Dispatch_Tasks(void) {
    while (SCH_head != NULL && SCH_head->RunMe > 0) {
        SCH_head->RunMe--;

        void (*taskFunc)(void) = SCH_head->pTask;
        uint32_t period = SCH_head->Period;

        sTask *temp = SCH_head;

        // Rút node đầu ra khỏi danh sách
        SCH_head = SCH_head->next;

        // Thực thi Task
        (*taskFunc)();

        // Tái lập lịch cho Task định kỳ
        if (period > 0) {
            SCH_Add_Task(taskFunc, period, period);
        }

        // Giải phóng bộ nhớ của node đã chạy xong
        free(temp);
    }
}


void SCH_Delete_Task(sTask *task) {
    if (SCH_head == NULL || task == NULL) return;

    sTask *current = SCH_head;
    sTask *previous = NULL;

    while (current != NULL) {
        if (current == task) {
            if (previous == NULL) { // delete head
                SCH_head = current->next;
                // Cộng dồn Delay vào node kế tiếp (nếu có)
                if (SCH_head != NULL)
                    SCH_head->Delay += current->Delay;
            } else {
                previous->next = current->next;
                // Cộng dồn Delay vào node kế tiếp (nếu có)
                if (current->next != NULL)
                    current->next->Delay += current->Delay;
            }
            free(current);
            return;
        }
        previous = current;
        current = current->next;
    }
}

// Hàm Report Status (Logging)
void SCH_Report_Status(void) {
    sTask *current = SCH_head;
    uint32_t accumulated_delay = 0;

    printf("-------------------------\r\n");
    printf("Linked List Task Status\r\n");
    printf("Abs. Time | Delta | Period | RunMe | Function\r\n");

    while (current != NULL) {
        accumulated_delay += current->Delay;

        printf(" %7lu  | %5lu | %5lu  | %5lu  | %p\r\n",
               (unsigned long)accumulated_delay,
               (unsigned long)current->Delay,
               (unsigned long)current->Period,
               current->RunMe,
               current->pTask);

        current = current->next;
    }
    printf("-------------------------\r\n");
}
