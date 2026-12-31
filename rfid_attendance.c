#include <lpc21xx.h>
#include <string.h>

// Pin Definitions

#define LCD_DATA  0x000000F0
#define LCD_RS    (1<<17)
#define LCD_EN    (1<<18)

#define BUZZER    (1<<19)
#define GREEN_LED (1<<20)
#define RED_LED   (1<<21)

// Function Declarations

void UART0_CONFIG(void);
void UART0_PROCESS(void);

void LCD_INIT(void);
void LCD_CMD(unsigned char);
void LCD_DATA_WRITE(unsigned char);
void LCD_STRING(unsigned char *);
void LCD_INTEGER(unsigned int);
void LCD_DELAY(unsigned int);
void LCD_DISPLAY(unsigned char *, unsigned char *);
void LCD_WRITE4(unsigned char);
void LCD_ENABLE(void);

void BUZZER_BEEP(void);
void BUZZER_ALARM(void);
void BUZZER_OFF(void);

void TIMER0_INIT(void);
void EINT_INIT(void);

void DISPLAY_COUNT(void);
void RESET_ATTENDANCE(void);
void PROCESS_SWITCHES(void);
void PROCESS_TIMERS(void);

__irq void TIMER0_ISR(void);
__irq void EINT0_ISR(void);
__irq void EINT1_ISR(void);

// RFID Variables

unsigned char card_buffer[13];
unsigned char receive_index = 0;

unsigned char attendance_status[5] = {0,0,0,0,0};

unsigned int total_present = 0;
unsigned int total_absent = 5;

// Interrupt Flags

volatile unsigned char count_request = 0;
volatile unsigned char reset_request = 0;

// Timer Variables

volatile unsigned long system_ticks = 0;

volatile unsigned long last_count_time = 0;
volatile unsigned long last_reset_time = 0;

// Buzzer Variables

unsigned char buzzer_status = 0;
unsigned long buzzer_stop_time = 0;

// LCD Variables

unsigned char lcd_mode = 0;
unsigned long lcd_stop_time = 0;


// Main Function

int main(void)
{
    unsigned char received_data;

    UART0_CONFIG();

    PINSEL0 &= ~(0x000FFFF0);

    PINSEL1 &= ~((3<<2) | (3<<4) |
                 (3<<6) | (3<<8) | (3<<10));

    IODIR0 |= LCD_DATA | LCD_RS | LCD_EN |
              GREEN_LED | RED_LED | BUZZER;

    IOCLR0 = GREEN_LED | RED_LED;

    IOSET0 = BUZZER;

    LCD_INIT();

    TIMER0_INIT();

    EINT_INIT();

    LCD_DISPLAY("RFID ATTENDANCE",
                "SCAN YOUR CARD");

    while(1)
    {
        // Read RFID Data

        if(U0LSR & 0x01)
        {
            received_data = U0RBR;

            card_buffer[receive_index] = received_data;

            receive_index++;

            if(receive_index >= 12)
            {
                card_buffer[12] = '\0';

                receive_index = 0;

                UART0_PROCESS();
            }
        }

        PROCESS_SWITCHES();

        PROCESS_TIMERS();
    }
}


// UART Configuration

void UART0_CONFIG(void)
{
    PINSEL0 = (PINSEL0 & ~0x0000000F) | 0x00000005;

    U0LCR = 0x83;

    U0DLL = 97;

    U0DLM = 0;

    U0LCR = 0x03;
}


// RFID Card Checking

void UART0_PROCESS(void)
{
    // Employee 1

    if(strcmp((char *)card_buffer,"060067849F7A") == 0)
    {
        if(attendance_status[0] == 0)
        {
            attendance_status[0] = 1;

            total_present++;

            total_absent = 5 - total_present;

            IOSET0 = GREEN_LED;
            IOCLR0 = RED_LED;

            LCD_DISPLAY("EMPLOYEE 1","PRESENT");

            BUZZER_BEEP();
        }
        else
        {
            LCD_DISPLAY("EMPLOYEE 1","ALREADY MARKED");
        }
    }

    // Employee 2

    else if(strcmp((char *)card_buffer,"0600679AE41F") == 0)
    {
        if(attendance_status[1] == 0)
        {
            attendance_status[1] = 1;

            total_present++;

            total_absent = 5 - total_present;

            IOSET0 = GREEN_LED;
            IOCLR0 = RED_LED;

            LCD_DISPLAY("EMPLOYEE 2","PRESENT");

            BUZZER_BEEP();
        }
        else
        {
            LCD_DISPLAY("EMPLOYEE 2","ALREADY MARKED");
        }
    }

    // Employee 3

    else if(strcmp((char *)card_buffer,"060067A7DD1B") == 0)
    {
        if(attendance_status[2] == 0)
        {
            attendance_status[2] = 1;

            total_present++;

            total_absent = 5 - total_present;

            IOSET0 = GREEN_LED;
            IOCLR0 = RED_LED;

            LCD_DISPLAY("EMPLOYEE 3","PRESENT");

            BUZZER_BEEP();
        }
        else
        {
            LCD_DISPLAY("EMPLOYEE 3","ALREADY MARKED");
        }
    }

    // Employee 4

    else if(strcmp((char *)card_buffer,"0600674E6C43") == 0)
    {
        if(attendance_status[3] == 0)
        {
            attendance_status[3] = 1;

            total_present++;

            total_absent = 5 - total_present;

            IOSET0 = GREEN_LED;
            IOCLR0 = RED_LED;

            LCD_DISPLAY("EMPLOYEE 4","PRESENT");

            BUZZER_BEEP();
        }
        else
        {
            LCD_DISPLAY("EMPLOYEE 4","ALREADY MARKED");
        }
    }

    // Employee 5

    else if(strcmp((char *)card_buffer,"0600674E634C") == 0)
    {
        if(attendance_status[4] == 0)
        {
            attendance_status[4] = 1;

            total_present++;

            total_absent = 5 - total_present;

            IOSET0 = GREEN_LED;
            IOCLR0 = RED_LED;

            LCD_DISPLAY("EMPLOYEE 5","PRESENT");

            BUZZER_BEEP();
        }
        else
        {
            LCD_DISPLAY("EMPLOYEE 5","ALREADY MARKED");
        }
    }

    // Unknown Card

    else
    {
        IOCLR0 = GREEN_LED;
        IOSET0 = RED_LED;

        LCD_DISPLAY("UNKNOWN CARD","ACCESS DENIED");

        BUZZER_ALARM();
    }

    lcd_mode = 1;

    lcd_stop_time = system_ticks + 1500;
}


// Timer Initialization

void TIMER0_INIT(void)
{
    T0TCR = 0x02;

    T0PR = 14999;

    T0MR0 = 1;

    T0MCR = 3;

    T0IR = 0xFF;

    VICIntSelect &= ~(1<<4);

    VICVectAddr0 = (unsigned long)TIMER0_ISR;

    VICVectCntl0 = 0x20 | 4;

    VICIntEnable |= (1<<4);

    T0TCR = 0x01;
}


// Timer Interrupt

__irq void TIMER0_ISR(void)
{
    system_ticks++;

    T0IR = 1;

    VICVectAddr = 0;
}


// External Interrupt Setup

void EINT_INIT(void)
{
    // EINT0 - P0.16

    PINSEL1 &= ~(3<<0);

    PINSEL1 |= (1<<0);

    // EINT1 - P0.14

    PINSEL0 &= ~(3<<28);

    PINSEL0 |= (2<<28);

    // Falling Edge

    EXTMODE |= (1<<0) | (1<<1);

    EXTPOLAR &= ~((1<<0) | (1<<1));

    EXTINT = 0x0F;

    // EINT0 Setup

    VICIntSelect &= ~(1<<14);

    VICVectAddr1 = (unsigned long)EINT0_ISR;

    VICVectCntl1 = 0x20 | 14;

    // EINT1 Setup

    VICIntSelect &= ~(1<<15);

    VICVectAddr2 = (unsigned long)EINT1_ISR;

    VICVectCntl2 = 0x20 | 15;

    VICIntEnable |= (1<<14) | (1<<15);
}


// EINT0 - Show Count

__irq void EINT0_ISR(void)
{
    if((system_ticks - last_count_time) >= 200)
    {
        last_count_time = system_ticks;

        count_request = 1;
    }

    EXTINT = (1<<0);

    VICVectAddr = 0;
}


// EINT1 - Reset

__irq void EINT1_ISR(void)
{
    if((system_ticks - last_reset_time) >= 200)
    {
        last_reset_time = system_ticks;

        reset_request = 1;
    }

    EXTINT = (1<<1);

    VICVectAddr = 0;
}


// Switch Processing

void PROCESS_SWITCHES(void)
{
    if(reset_request)
    {
        reset_request = 0;

        RESET_ATTENDANCE();
    }

    if(count_request)
    {
        count_request = 0;

        DISPLAY_COUNT();

        lcd_mode = 2;

        lcd_stop_time = system_ticks + 3000;
    }
}


// Display Attendance Count

void DISPLAY_COUNT(void)
{
    LCD_CMD(0x01);

    LCD_CMD(0x80);

    LCD_STRING("PRESENT: ");

    LCD_INTEGER(total_present);

    LCD_CMD(0xC0);

    LCD_STRING("ABSENT : ");

    LCD_INTEGER(total_absent);
}


// Reset Attendance

void RESET_ATTENDANCE(void)
{
    unsigned char i;

    for(i=0; i<5; i++)
    {
        attendance_status[i] = 0;
    }

    total_present = 0;

    total_absent = 5;

    IOCLR0 = GREEN_LED | RED_LED;

    BUZZER_OFF();

    LCD_DISPLAY("ATTENDANCE","RESET SUCCESS");

    lcd_mode = 3;

    lcd_stop_time = system_ticks + 2000;
}


// Buzzer Beep

void BUZZER_BEEP(void)
{
    IOCLR0 = BUZZER;

    buzzer_status = 1;

    buzzer_stop_time = system_ticks + 150;
}


// Buzzer Alarm

void BUZZER_ALARM(void)
{
    IOCLR0 = BUZZER;

    buzzer_status = 1;

    buzzer_stop_time = system_ticks + 5000;
}


// Buzzer OFF

void BUZZER_OFF(void)
{
    IOSET0 = BUZZER;

    buzzer_status = 0;
}


// Timer Processing

void PROCESS_TIMERS(void)
{
    // Buzzer OFF Timing

    if(buzzer_status &&
       (long)(system_ticks - buzzer_stop_time) >= 0)
    {
        BUZZER_OFF();
    }

    // LCD Message Timing

    if(lcd_mode != 0 &&
       (long)(system_ticks - lcd_stop_time) >= 0)
    {
        if(lcd_mode == 1)
        {
            DISPLAY_COUNT();

            lcd_mode = 2;

            lcd_stop_time = system_ticks + 2500;
        }
        else
        {
            LCD_DISPLAY("RFID ATTENDANCE",
                        "SCAN YOUR CARD");

            lcd_mode = 0;
        }
    }
}


// LCD Delay

void LCD_DELAY(unsigned int count)
{
    unsigned int i;

    for(i=0; i<count; i++);
}


// LCD Enable

void LCD_ENABLE(void)
{
    IOSET0 = LCD_EN;

    LCD_DELAY(1000);

    IOCLR0 = LCD_EN;

    LCD_DELAY(2000);
}


// LCD 4-Bit Write

void LCD_WRITE4(unsigned char data)
{
    IOCLR0 = LCD_DATA;

    IOSET0 = data & 0xF0;

    LCD_ENABLE();
}


// LCD Command

void LCD_CMD(unsigned char cmd)
{
    IOCLR0 = LCD_RS;

    LCD_WRITE4(cmd & 0xF0);

    LCD_WRITE4((cmd << 4) & 0xF0);

    if(cmd == 0x01 || cmd == 0x02)
    {
        LCD_DELAY(50000);
    }
}


// LCD Data Write

void LCD_DATA_WRITE(unsigned char data)
{
    IOSET0 = LCD_RS;

    LCD_WRITE4(data & 0xF0);

    LCD_WRITE4((data << 4) & 0xF0);
}


// LCD Initialization

void LCD_INIT(void)
{
    LCD_DELAY(50000);

    IOCLR0 = LCD_RS;

    LCD_WRITE4(0x30);

    LCD_DELAY(50000);

    LCD_WRITE4(0x30);

    LCD_DELAY(10000);

    LCD_WRITE4(0x30);

    LCD_DELAY(10000);

    LCD_WRITE4(0x20);

    LCD_DELAY(10000);

    LCD_CMD(0x28);

    LCD_CMD(0x0C);

    LCD_CMD(0x06);

    LCD_CMD(0x01);

    LCD_CMD(0x80);
}


// LCD String

void LCD_STRING(unsigned char *str)
{
    while(*str)
    {
        LCD_DATA_WRITE(*str++);
    }
}


// LCD Integer

void LCD_INTEGER(unsigned int num)
{
    unsigned char digits[5];

    unsigned char i = 0;

    if(num == 0)
    {
        LCD_DATA_WRITE('0');

        return;
    }

    while(num > 0)
    {
        digits[i] = (num % 10) + '0';

        num = num / 10;

        i++;
    }

    while(i > 0)
    {
        LCD_DATA_WRITE(digits[--i]);
    }
}


// LCD Display

void LCD_DISPLAY(unsigned char *line1,
                 unsigned char *line2)
{
    LCD_CMD(0x01);

    LCD_CMD(0x80);

    LCD_STRING(line1);

    LCD_CMD(0xC0);

    LCD_STRING(line2);
}
