#ifndef TIMER_H_
#define TIMER_H_

#include <stdint.h>

void Timer1_Init(uint32_t initialSeconds);
uint32_t Timer1_GetSeconds(void);

#endif
