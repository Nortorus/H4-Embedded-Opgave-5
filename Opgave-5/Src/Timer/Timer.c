#include <avr/io.h>
#include <avr/interrupt.h>
#include "../../Include/ProjectDefines.h"
#include "../../Include/Timer/Timer.h"

static volatile uint32_t totalSeconds = 0;

void Timer1_Init(uint32_t initialSeconds)
{
    TIMER_LED_DDR |= (1 << TIMER_LED_PIN);
    TIMER_LED_PORT &= ~(1 << TIMER_LED_PIN);

    TCCR1A = 0;
    TCCR1B = 0;
    TCNT1 = 0;
    totalSeconds = initialSeconds;
    OCR1A = (uint16_t)((F_CPU / 1024UL) - 1UL); /* 1 Hz ved 16 MHz */
    TCCR1B |= (1 << WGM12);                    /* CTC */
    TCCR1B |= (1 << CS12) | (1 << CS10);       /* Prescaler 1024 */
    TIMSK1 |= (1 << OCIE1A);
}

ISR(TIMER1_COMPA_vect)
{
    totalSeconds++;
    TIMER_LED_PORT ^= (1 << TIMER_LED_PIN);
}

uint32_t Timer1_GetSeconds(void)
{
    uint32_t value;
    uint8_t oldSREG = SREG;
    cli(); value = totalSeconds; SREG = oldSREG;
    return value;
}
