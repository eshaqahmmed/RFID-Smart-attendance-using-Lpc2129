# RFID-Based Employee Attendance System using ARM7 LPC2129

## Project Description

This project is an RFID-Based Employee Attendance System developed using the ARM7 LPC2129 microcontroller. It uses an RFID reader to identify employees and automatically mark their attendance.

When an authorized RFID card is scanned, the employee's attendance is marked as **PRESENT**. The LCD displays the employee number and attendance status.

The system also uses LEDs and a buzzer to indicate successful and unsuccessful card scanning.

## Components Used

- ARM7 LPC2129 Microcontroller
- RFID Reader
- RFID Cards
- 16x2 LCD Display
- Buzzer
- Green LED
- Red LED
- Push Buttons

## Features

- Automatic employee identification using RFID.
- Attendance marking for five employees.
- Prevents duplicate attendance entries during the current power session.
- Displays employee attendance status on the LCD.
- Shows present and absent counts.
- Green LED indication for valid cards.
- Red LED indication for unknown cards.
- Buzzer alert for successful and invalid card scans.
- Push button to display attendance count.
- Push button to reset attendance.

## Working Principle

1. The RFID reader reads the employee's RFID card.
2. The RFID data is received by the LPC2129 through UART0.
3. The microcontroller compares the received card ID with the stored card IDs.
4. If the card is valid and attendance has not already been marked, attendance is marked as PRESENT.
5. The green LED turns ON and the buzzer gives a short beep.
6. If the card is unknown, the red LED turns ON and the buzzer gives an alarm.
7. The LCD displays the attendance status.
8. Push buttons are used to display the attendance count and reset attendance.

## Communication and Interrupts

- **UART0:** Receives RFID card data.
- **Timer0:** Generates a 1 ms time reference, assuming the configured peripheral clock is 15 MHz.
- **EINT0:** Requests display of present and absent counts.
- **EINT1:** Requests attendance reset.

## Software Requirements

- Embedded C
- Keil µVision
- ARM7 LPC2129
- Flash Magic

## Hardware Connections

| Component | LPC2129 Pin |
|---|---|
| LCD Data | P0.4 – P0.7 |
| LCD RS | P0.8 |
| LCD EN | P0.9 |
| Green LED | P0.10 |
| Red LED | P0.11 |
| Buzzer | P0.12 |
| RFID UART0 RX | P0.1 |
| EINT0 | P0.16 |
| EINT1 | P0.14 |

## Applications

- Employee attendance management.
- College attendance systems.
- Office access monitoring.
- RFID-based identification systems.

## Future Improvements

- Store attendance data in EEPROM.
- Add real-time date and time.
- Upload attendance data to an IoT cloud platform.
- Generate daily attendance reports.

## Conclusion

The RFID-Based Employee Attendance System provides an automatic method of recording employee attendance using the ARM7 LPC2129 microcontroller. It reduces manual work and prevents duplicate attendance marking during a power session.

## Author

**Eshaq Ahmmed A**

## Implementation Notes

- Attendance values are stored in RAM in the current program. Therefore, attendance records are lost when the microcontroller is powered OFF or reset. EEPROM or other non-volatile storage is required to retain records.
- The Timer0 configuration assumes a 15 MHz peripheral clock. Verify the actual PCLK and UART baud-rate settings for the target hardware before deployment.
