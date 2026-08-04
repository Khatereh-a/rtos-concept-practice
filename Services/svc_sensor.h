/* svc_sensor.h */
#ifndef SVC_SENSOR_H
#define SVC_SENSOR_H

#include <stdint.h>

/* Create the Sensor task. Call once from main(), before osKernelStart(). */
void Sensor_Init(void);

#endif
