
#include "Include/ProjectDefines.h"
#include <avr/io.h>
#include <avr/interrupt.h>
#include <avr/eeprom.h>
#include <stdio.h>
#include <string.h>
#include "Include/Display/ssd1306_328pb.h"
#include "Include/RingBuffer/RingBuffer.h"
#include "Include/Uart/Uart.h"
#include "Include/ExtInt/ExtInt.h"
#include "Include/Timer/Timer.h"

/* EEPROM gemmer antal hele minutter. */
static uint32_t EEMEM savedMinutesEeprom;
static uint32_t savedMinutes;
static uint8_t lastFive[5] = {0, 0, 0, 0, 0};
static uint8_t lastFiveIndex = 0;
static uint8_t displayReady = 0;

static void DisplayUpdate(void)
{
    char line[22];
    uint32_t seconds = Timer1_GetSeconds();

    snprintf(line, sizeof(line), "# DOWN INT: %u", ExtInt_GetDownCount());
    ssd1306_write_line(0, line);

    snprintf(line, sizeof(line), "# UP INT: %u", ExtInt_GetUpCount());
    ssd1306_write_line(1, line);

    snprintf(line, sizeof(line), "TIME: %lu S", (unsigned long)seconds);
    ssd1306_write_line(2, line);

    snprintf(line, sizeof(line), "%03u %03u %03u %03u %03u",
             lastFive[lastFiveIndex],
             lastFive[(lastFiveIndex + 1) % 5],
             lastFive[(lastFiveIndex + 2) % 5],
             lastFive[(lastFiveIndex + 3) % 5],
             lastFive[(lastFiveIndex + 4) % 5]);

    ssd1306_write_line(3, line);

    ssd1306_write_line(4, "EMBEDDED STYRER !!!");

    snprintf(line, sizeof(line), "RINGBUFFER: %s", "READY");
    ssd1306_write_line(5, line);

    snprintf(line, sizeof(line), "OVERRUNS: %u", RingBuffer_GetOverrunCount());
    ssd1306_write_line(6, line);

    ssd1306_write_line(7, "UART0 -> UART1");
}

static void SaveMinutesIfNeeded(void)
{
    uint32_t seconds = Timer1_GetSeconds();
    uint32_t minutes = seconds / 60UL;

    if (minutes > savedMinutes)
    {
        savedMinutes = minutes;
        eeprom_update_dword(&savedMinutesEeprom, savedMinutes);
    }
}

int main(void)
{
    uint8_t value;
    uint8_t lostValue;

    uint32_t lastDisplaySecond = 0;
    uint16_t lastDown = 0;
    uint16_t lastUp = 0;
    uint16_t lastOverruns = 0;

    savedMinutes = eeprom_read_dword(&savedMinutesEeprom);

    if (savedMinutes == 0xFFFFFFFFUL)
    {
        savedMinutes = 0;
    }

    RingBuffer_Init();
    UART_Init();
    ExtInt_Init();
    Timer1_Init(savedMinutes * 60UL);

    sei();

    if (ssd1306_init() == 0)
    {
        ssd1306_clear();
        displayReady = 1;
        ssd1306_write_line(4, "EMBEDDED STYRER !!!");
        DisplayUpdate();
    }

    while (1)
    {
        /* Når ':' modtages på UART0, sendes brugernavnet på UART1. */
        if (UART_TakeUsernameRequest())
        {
            UART1_SendByte(':');
            UART1_SendString(USERNAME);
            UART1_SendByte(':');
        }

        /* Hent modtagne bytes fra ringbufferen og send dem videre. */
        while (RingBuffer_Pop(&value))
        {
            UART1_SendByte(value);

            lastFive[lastFiveIndex] = value;
            lastFiveIndex = (uint8_t)((lastFiveIndex + 1) % 5);
        }

        /* Rapportér mistet byte som ;tal; på UART1. */
        if (RingBuffer_TakeLostValue(&lostValue))
        {
            UART1_SendByte(';');
            UART1_SendNumber(lostValue);
            UART1_SendByte(';');

            if (displayReady)
            {
                DisplayUpdate();
            }
        }

        SaveMinutesIfNeeded();

        /* Opdater displayet, når værdierne ændrer sig. */
        if (Timer1_GetSeconds() != lastDisplaySecond ||
            ExtInt_GetDownCount() != lastDown ||
            ExtInt_GetUpCount() != lastUp ||
            RingBuffer_GetOverrunCount() != lastOverruns)
        {
            lastDisplaySecond = Timer1_GetSeconds();
            lastDown = ExtInt_GetDownCount();
            lastUp = ExtInt_GetUpCount();
            lastOverruns = RingBuffer_GetOverrunCount();

            if (displayReady)
            {
                DisplayUpdate();
            }
        }
    }
}
