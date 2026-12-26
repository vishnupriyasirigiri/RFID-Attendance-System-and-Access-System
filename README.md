# ARM Microcontroller-Based Secure RFID Employee Attendance and Access Management System

## About the Project

This is an RFID based attendance and access control system developed using the LPC2129 ARM7 microcontroller and Linux.

The main purpose of this project is to record employee attendance using RFID cards. Each employee has a unique RFID card ID and name stored in the employee database.

The project has two parts. The first part is developed using Keil for the LPC2129 microcontroller, and the second part is developed using Linux to receive and process the RFID data.

The LPC2129 reads the RFID card information and gets the current date and time from the RTC module. This information is transmitted to the Linux system through UART communication. The Linux program checks the received card ID with the employee database and records the employee's IN and OUT timings.

## Hardware Requirements

- LPC2129 ARM7 Microcontroller
- EM18 RFID Reader
- RFID Cards
- DS3231 RTC Module
- UART to USB Converter
- Connecting Wires
- Power Supply

## Software Requirements

- Embedded C
- Keil µVision IDE
- Linux
- GCC Compiler

## Communication Protocols

**UART:** Used for communication between the LPC2129 microcontroller and Linux system. RFID card details and date and time information are transmitted through UART.

**I2C:** Used for interfacing the RTC module with the LPC2129 to get the current date and time.

## Working

1. The employee scans their RFID card using the RFID reader.
2. The LPC2129 receives the RFID card ID.
3. The RTC module provides the current date and time.
4. The card ID and date and time information are transmitted to Linux through UART.
5. The Linux program receives the transmitted string.
6. The received RFID ID is checked with the employee details stored in `data.txt`.
7. If the card ID matches, the employee name is identified.
8. The program checks the previous records in the `employ` file.
9. Based on the number of previous records, the attendance is marked as IN TIME or OUT TIME.
10. The new attendance record is added to the `employ` file.

If an unknown RFID card or invalid data is received, the program displays an error message.

## Employee Database

The `data.txt` file contains RFID card IDs and employee names.

| RFID ID | Name |
|---|---|
| 4900C8FDDCA0 | vector |
| 4900C90233B1 | india |
| 4900C8E53F5B | santhosh |

## Attendance Log

The `employ` file stores employee attendance records.

Each record contains the employee name, attendance type, date, time and RFID card ID.

Example:

```text
name=vector IN TIME 23/12/2026 09:00:12 ID 4900C8FDDCA0
name=india IN TIME 23/12/2026 09:05:25 ID 4900C90233B1
name=santhosh IN TIME 23/12/2026 09:10:40 ID 4900C8E53F5B
name=vector OUT TIME 23/12/2026 13:00:15 ID 4900C8FDDCA0
name=india OUT TIME 23/12/2026 13:10:30 ID 4900C90233B1
name=santhosh OUT TIME 23/12/2026 13:15:45 ID 4900C8E53F5B
```

The program checks the previous number of records for each RFID card.

- Even number of previous records: IN TIME
- Odd number of previous records: OUT TIME

## Project Files

| File | Description |
|---|---|
| `keil_main.c` | Main program for LPC2129 |
| `linux_main.c` | Linux program for receiving and processing RFID data |
| `data.txt` | Stores employee RFID IDs and names |
| `employ` | Stores employee attendance records |
| `uart0_driver.c` | UART driver |
| `uart_interrupt.c` | UART interrupt handling |
| `i2c_driver.c` | I2C driver |
| `rtc_i2c.c` | RTC interfacing |
| `delay.c` | Delay functions |
| `header.h` | Header file |

## Test Cases

- Scanning a registered RFID card.
- Scanning an unknown RFID card.
- Recording employee IN time.
- Recording employee OUT time.
- Scanning the same card multiple times.
- Scanning different employee cards.
- Sending invalid RFID data.
- Sending invalid date and time information.
- Handling empty received data.
- Handling missing database and attendance files.

## Future Improvements

- Adding an LCD display.
- Calculating employee working hours.
- Generating daily and monthly attendance reports.
- Improving attendance record management.

## Author

**Vishnupriya Sirigiri**

GitHub: [vishnupriyasirigiri](https://github.com/vishnupriyasirigiri)
