#include <avr/io.h>
#include <avr/interrupt.h>
#include "../../Include/ProjectDefines.h"
#include "../../Include/ExtInt/ExtInt.h"

static volatile uint16_t downCount = 0;
static volatile uint16_t upCount = 0;

void ExtInt_Init(void)
{
    DDRD &= ~(1 << DDD2);       /* PD2 / INT0 som input */
    PORTD |= (1 << PORTD2);     /* Intern pull-up; knap mellem PD2 og GND */

    EXT_LED_DDR |= (1 << EXT_LED_PIN);
    EXT_LED_PORT &= ~(1 << EXT_LED_PIN);

    EICRA &= ~((1 << ISC00) | (1 << ISC01));
    EICRA |= (1 << ISC01);      /* Første interrupt: faldende flanke */
    EIFR |= (1 << INTF0);
    EIMSK |= (1 << INT0);
}

ISR(INT0_vect)
{
    EXT_LED_PORT ^= (1 << EXT_LED_PIN);

    if (EICRA & (1 << ISC00))
    {
        upCount++;
        EICRA &= ~((1 << ISC00) | (1 << ISC01));
        EICRA |= (1 << ISC01);  /* Skift tilbage til faldende flanke */
    }
    else
    {
        downCount++;
        EICRA |= (1 << ISC00) | (1 << ISC01); /* Skift til stigende flanke */
    }
}

uint16_t ExtInt_GetDownCount(void)
{
    uint16_t value;
    uint8_t oldSREG = SREG;
    cli(); value = downCount; SREG = oldSREG;
    return value;
}

uint16_t ExtInt_GetUpCount(void)
{
    uint16_t value;
    uint8_t oldSREG = SREG;
    cli(); value = upCount; SREG = oldSREG;
    return value;
}
