#include <avr/io.h>
#include <avr/interrupt.h>
#include "../../Include/RingBuffer/RingBuffer.h"

static volatile uint8_t buffer[RINGBUFFER_SIZE];
static volatile uint8_t head = 0;
static volatile uint8_t tail = 0;
static volatile uint16_t overrunCount = 0;
static volatile uint8_t lostValue = 0;
static volatile uint8_t lostPending = 0;

void RingBuffer_Init(void)
{
    uint8_t oldSREG = SREG;
    cli();
    head = 0;
    tail = 0;
    overrunCount = 0;
    lostValue = 0;
    lostPending = 0;
    SREG = oldSREG;
}

/* Kaldes fra UART0 RX-interruptet. En plads holdes fri for at skelne fuld/tom. */
bool RingBuffer_PushFromISR(uint8_t value)
{
    uint8_t next = (uint8_t)((head + 1) & (RINGBUFFER_SIZE - 1));
    if (next == tail)
    {
        if (overrunCount < 65535) overrunCount++;
        lostValue = value;
        lostPending = 1;
        return false;
    }

    buffer[head] = value;
    head = next;
    return true;
}

bool RingBuffer_Pop(uint8_t *value)
{
    if (tail == head) return false;
    *value = buffer[tail];
    tail = (uint8_t)((tail + 1) & (RINGBUFFER_SIZE - 1));
    return true;
}

bool RingBuffer_TakeLostValue(uint8_t *value)
{
    bool available = false;
    uint8_t oldSREG = SREG;
    cli();
    if (lostPending)
    {
        *value = lostValue;
        lostPending = 0;
        available = true;
    }
    SREG = oldSREG;
    return available;
}

uint16_t RingBuffer_GetOverrunCount(void)
{
    uint16_t result;
    uint8_t oldSREG = SREG;
    cli();
    result = overrunCount;
    SREG = oldSREG;
    return result;
}
