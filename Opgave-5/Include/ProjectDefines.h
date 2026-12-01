#ifndef PROJECT_DEFINES_H_
#define PROJECT_DEFINES_H_

#define F_CPU 16000000UL
#define UART_BAUD 9600UL
#define UART_UBRR ((F_CPU / (8UL * UART_BAUD)) - 1UL) /* Double speed */

/* Brugernavn fra opgavebeskrivelsens tabel: Mads -> Mikkel */
#define USERNAME "Mikkel"

/* LED-pins: PB5 for eksternt interrupt, PB2 for Timer1 */
#define EXT_LED_DDR DDRB
#define EXT_LED_PORT PORTB
#define EXT_LED_PIN PB5
#define TIMER_LED_DDR DDRB
#define TIMER_LED_PORT PORTB
#define TIMER_LED_PIN PB2

#endif
