# Car Black Box - PIC16F877A Implementation

## Project Overview
This project is an automotive data logger developed in C for the PIC16F877A microcontroller. It monitors vehicle status and logs "events" into external EEPROM memory via I2C.

## Features in this Code
- **Event Logging:** Captures Gear changes (GN, G1-G4) and Collisions (C).
- **Speed Sensing:** Uses a Potentiometer (ADC) to simulate vehicle speed.
- **EEPROM Storage:** Uses I2C to store logs persistently.
- **UART Communication:** Logs can be "downloaded" to a PC via Serial Terminal (9600 baud).
- **Password Protection:** Secure access to the internal menu.

## Operation
1. Compile and load the .hex to PicsimLab emulator
2. **Dashboard:** The default screen shows `TIME`, `EVENT`, and `SPEED`.
3. **Changing Gears:** Press **SW2** to increase gear and **SW3** to decrease.
4. **Login:** Press **SW4** or **SW5** to enter the login screen. 
   - Enter the password, default password is **1010**.
   - After 3 failed attempts, the system locks (handled via Timer2).

## Memory Mapping
- **EEPROM 0x00:** Stores the 4-digit system password.
- **EEPROM 0x05+:** Circular buffer for event logs.

---
