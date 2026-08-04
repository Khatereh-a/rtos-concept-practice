/* svc_sensor.c */
#include "svc_sensor.h"
#include "cmsis_os.h"
#include "main.h"

/* ---- private data: only this file can see it ---- */
static osThreadId_t sensorTaskHandle;

static const osThreadAttr_t sensorTask_attr = { .name = "Sensor", .stack_size =
		256 * 4, /* 256 words */
.priority = (osPriority_t) osPriorityNormal, };

/* values we want to watch in Live Expressions */
//volatile uint32_t sensor_cycles = 0;
volatile uint32_t sensor_gap[20];
volatile uint32_t sensor_overrun_count = 0;
#define SENSOR_PERIOD_MS 100
#define TEST_BUSY_MS 30
/* ---- private function ---- */
static void Test_Busy_Wait_30ms(void) {
	uint32_t prevWake = osKernelGetTickCount();
	uint32_t elapsed = 0;
	while (elapsed < TEST_BUSY_MS) {
		uint32_t now = osKernelGetTickCount();
		elapsed = now - prevWake;
	}
}


static void Sensor_Task(void *arg) {

	(void) arg;
	uint32_t sampleIdx = 0;
	uint32_t tickTarget = osKernelGetTickCount(); /* ONCE, before the loop */
	uint32_t prevWake = tickTarget;

	for (;;) {
		Test_Busy_Wait_30ms();
		//HAL_GPIO_TogglePin(GPIOA, LED1_Pin); /* placeholder work for now */
		//sensor_cycles++;
		tickTarget += SENSOR_PERIOD_MS;
		if (osDelayUntil(tickTarget) != osOK) {
			sensor_overrun_count++;
			tickTarget = osKernelGetTickCount(); /* resync */
		}
		//osDelayUntil(ticks);
		//osDelay(SENSOR_PERIOD_MS);
		uint32_t now = osKernelGetTickCount(); /* read ONCE */
		if (sampleIdx < 20) {
			sensor_gap[sampleIdx] = now - prevWake;
			sampleIdx++;
		}
		prevWake = now;
	}
}


/* ---- public function ---- */
void Sensor_Init(void) {
	sensorTaskHandle = osThreadNew(Sensor_Task, NULL, &sensorTask_attr);
	/*watch sensorTaskHandle in Live Expressions if it is 0, the task was never created*/

}
