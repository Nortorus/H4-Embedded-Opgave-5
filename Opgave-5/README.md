# Opgave 5 – ATmega328PB

Projektet bygger videre på det udleverede SSD1306-displayprojekt og indeholder moduler til Ringbuffer, UART, eksternt interrupt og Timer1.

## Valgte forbindelser

- **UART0 (modtagelse):** PD0/RXD0. CP2102/den valgte modpart sender data ind her.
- **UART1 (afsendelse):** PB3/TXD1. Data, brugernavn og overrun-beskeder sendes ud her.
- **UART1 RX:** PB4/RXD1 (ikke brugt i denne løsning).
- **Knap:** PD2/INT0 til GND. Intern pull-up er aktiveret.
- **LED ved INT0:** PB5.
- **LED ved Timer1:** PB2.
- **SSD1306:** TWI0 på PC4/SDA og PC5/SCL, I2C-adresse 0x3C.

Kontrollér boardets pinout, før du tilslutter eksterne LED'er eller knapper. Hvis LED'erne sidder på andre pins på jeres opstilling, skal `ProjectDefines.h` og eventuelt `ExtInt.c`/`Timer.c` tilpasses.

## Kommunikation

Begge UART'er er sat til **115200 baud, 8N1**, som standardværdien i den viste Avalonia Ringbuffer Tester.

1. Mikrocontrolleren venter på `:` på UART0.
2. Når `:` modtages, sender UART1 `:Mikkel:`.
3. Mikrocontrolleren venter derefter på `;` på UART0.
4. Efter `;` modtages bytes på UART0 og lægges i Ringbufferen.
5. Hovedprogrammet læser Ringbufferen og sender hver byte videre på UART1.
6. Hvis Ringbufferen er fuld, ignoreres den nye byte. Den senest mistede byte rapporteres på UART1 som `;tal;`.

Brugernavnet er sat til **Mikkel**, fordi det er brugernavnet ud for Mads i opgavebeskrivelsens tabel. Hvis det ikke er dit brugernavn, ændres `USERNAME` i `Include/ProjectDefines.h`.

Ringbufferen har 128 pladser, hvoraf 127 kan bruges, fordi én plads holdes fri for at skelne mellem fuld og tom buffer.

## Display

- Linje 1: Antal faldende flanker.
- Linje 2: Antal stigende flanker.
- Linje 3: Samlet antal sekunder.
- Linje 4: De fem seneste bytes, vist som decimaltal.
- Linje 5: `EMBEDDED STYRER !!!`.
- Linje 6: Ringbuffer-status.
- Linje 7: Antal overrun-hændelser.
- Linje 8: UART-retning.

## EEPROM

Som ekstra funktion gemmes antal hele minutter i EEPROM. Ved opstart læses minutværdien, og Timer1 fortsætter sekundtælleren fra den gemte tid. EEPROM opdateres, når endnu et helt minut er gået.

## Byg og test

1. Åbn `Opgave-5` som MPLAB/VS Code-projekt.
2. Kontrollér at projektets device er **ATmega328PB**, compiler er XC8, og DFP er installeret.
3. Kontrollér `toolSerial` i `.vscode/SSD1306Display.mplab-local.json`. Den skal være serienummeret på dit eget board. Brug `MPLAB: List connected tools` i Command Palette for at finde det.
4. Byg med `Ctrl+Shift+B` og download programmet til boardet.
5. Start den anden parts Avalonia-app med UART0 som TX-port og UART1 som RX-port. Begge porte skal stå til 115200 baud.
6. Start testen. Appen skal sende `:` først, modtage `:Mikkel:`, sende `;` og derefter sende bytes 0–255 gentagne gange.

## Vigtige noter

- Koden er skrevet til ATmega328PB ved 16 MHz.
- Mekanisk kontakt-prel kan give ekstra interrupt-flanker. Hvis tællerne bliver højere end forventet, skal der tilføjes debounce.
- Denne ZIP er ikke blevet bygget med XC8 i dette miljø. Byg projektet lokalt i MPLAB og send eventuelle compilerfejl, så de kan rettes.
