/* svc_storage.c */
#include "svc_storage.h"
#include "cmsis_os.h"
#include "main.h"

static osThreadId_t storageTaskHandle;

static const osThreadAttr_t storageTask_attr = { .name = "Storage",
		.stack_size = 768 * 4, /* big: FatFS comes later */
		.priority = (osPriority_t) osPriorityLow, /* slow worker, low priority */
};

volatile uint32_t storage_cycles = 0;

static void Storage_Task(void *arg) {
	(void) arg;

	for (;;) {
		HAL_GPIO_TogglePin(GPIOA, LED2_Pin);
		storage_cycles++;

		osDelay(2000); /* M2 changes this to a queue wait */
	}
}

void Storage_Init(void) {
	storageTaskHandle = osThreadNew(Storage_Task, NULL, &storageTask_attr);
}
