Sensor task: 30ms work, 100ms period.
  osDelay      -> gaps of 130ms (work time added every cycle)
  osDelayUntil -> gaps of 100ms (fixed)

Contains a deliberate busy-wait loop to make the drift visible.
Experiment code - starves lower-priority tasks by design.
