
#include <avr/io.h>
#include <avr/interrupt.h>
#include "../../Include/ProjectDefines.h"
#include "../../Include/Uart/Uart.h"
#include "../../Include/RingBuffer/RingBuffer.h"

static volatile uint8_t receiveState = 0; /* 0=venter på ':', 1=venter på ';', 2=aktiv */
static volatile uint8_t usernamePending = 0;

void UART_Init(void)
{
    /* UART0: modtager fra CP2102 / den anden part. */
    UBRR0H = (uint8_t)(UART_UBRR >> 8);
    UBRR0L = (uint8_t)UART_UBRR;
    UCSR0A = (1 << U2X0); /* Double speed: 9600 baud ved 16 MHz */
    UCSR0B = (1 << RXEN0) | (1 << TXEN0) | (1 << RXCIE0);
    UCSR0C = (1 << UCSZ01) | (1 << UCSZ00); /* 8N1 */

    /* UART1: sender data tilbage til den anden part. */
    UBRR1H = (uint8_t)(UART_UBRR >> 8);
    UBRR1L = (uint8_t)UART_UBRR;
    UCSR1A = (1 << U2X1);
    UCSR1B = (1 << TXEN1);
    UCSR1C = (1 << UCSZ11) | (1 << UCSZ10); /* 8N1 */
}

void UART1_SendByte(uint8_t value)
{
    while (!(UCSR1A & (1 << UDRE1))) { }
    UDR1 = value;
}

void UART1_SendString(const char *text)
{
    while (*text)
    {
        UART1_SendByte((uint8_t)*text++);
    }
}

void UART1_SendNumber(uint32_t value)
{
    char digits[10];
    uint8_t count = 0;

    do
    {
        digits[count++] = (char)('0' + (value % 10));
        value /= 10;
    } while (value && count < sizeof(digits));

    while (count)
    {
        UART1_SendByte((uint8_t)digits[--count]);
    }
}


ISR(USART0_RX_vect)
{
    uint8_t value = UDR0;

    if (receiveState == 0)
    {
        if (value == ':')
        {
            RingBuffer_Init();
            usernamePending = 1;
            receiveState = 2;
        }
    }
    else
    {
        RingBuffer_PushFromISR(value);
    }
}


uint8_t UART_TakeUsernameRequest(void)
{
    uint8_t result;
    uint8_t oldSREG = SREG;

    cli();
    result = usernamePending;
    usernamePending = 0;
    SREG = oldSREG;

    return result;
}
