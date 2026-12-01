#ifndef EXTINT_H_
#define EXTINT_H_

#include <stdint.h>

void ExtInt_Init(void);
uint16_t ExtInt_GetDownCount(void);
uint16_t ExtInt_GetUpCount(void);

#endif
