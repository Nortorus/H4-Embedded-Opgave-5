#ifndef RINGBUFFER_H_
#define RINGBUFFER_H_

#include <stdint.h>
#include <stdbool.h>

#define RINGBUFFER_SIZE 128

void RingBuffer_Init(void);
bool RingBuffer_PushFromISR(uint8_t value);
bool RingBuffer_Pop(uint8_t *value);
bool RingBuffer_TakeLostValue(uint8_t *value);
uint16_t RingBuffer_GetOverrunCount(void);

#endif
