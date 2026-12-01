#ifndef UART_H_
#define UART_H_

#include <stdint.h>
#include <stdbool.h>

void UART_Init(void);
uint8_t UART_TakeUsernameRequest(void);
void UART1_SendByte(uint8_t value);
void UART1_SendString(const char *text);
void UART1_SendNumber(uint32_t value);

#endif
