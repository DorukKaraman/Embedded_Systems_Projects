//essential libraries
#include "mbed.h"
#include "TextLCD.h"
#include "Keypad.h"
#include "hcsr04.h"
#include <stdio.h>
//port adjustments
TextLCD LCDscreen(PTE20, PTE21, PTE22, PTE23, PTE29, PTC1, TextLCD::LCD16x2);
Keypad keyboard(PTA12, PTD4, PTA2, PTA1, PTC9, PTC8, PTA5, PTA4);
HCSR04 ultrasonicSensor(PTD7, PTD6);
DigitalOut redBuiltIn(LED1);
DigitalOut ngreenBuiltIn(LED2);
DigitalOut nblueBuiltIn(LED3);
DigitalOut buzzer(PTB9);
AnalogIn micanalog(PTB0);
DigitalIn micdigital(PTD5);
SPI spi(PTD2, PTD3, PTD1);          // Arduino compatible MOSI, MISO, SCLK
DigitalOut cs(PTD0);                // Chip select
int maxanalog = 0;
char button;
int registered = 1;
char buttonsPressed[4] = {0,0,0,0};
bool dValue = true;
int distance = 50; //has to be over 10
int referancevalue;
const unsigned char led1[]= {
    0x00,0x7E,0x7E,0x3C,0x3C,0x18,0x18,0x00
};                                               //play button sign
const unsigned char led2[]= {
    0x00,0x7E,0x7E,0x00,0x00,0x7E,0x7E,0x00
};                                              // stop button sign
/// Send two bytes to SPI bus
void SPI_Write2(unsigned char MSB, unsigned char LSB)
{
    cs = 0;                         // Set CS Low
    spi.write(MSB);                 // Send two bytes
    spi.write(LSB);
    cs = 1;                         // Set CS High
}
/// MAX7219 initialisation
void Init_MAX7219(void)
{
    SPI_Write2(0x09, 0x00);         // Decoding off
    SPI_Write2(0x0A, 0x08);         // Brightness to intermediate
    SPI_Write2(0x0B, 0x07);         // Scan limit = 7
    SPI_Write2(0x0C, 0x01);         // Normal operation mode
    SPI_Write2(0x0F, 0x0F);         // Enable display test
    wait_ms(500);                   // 500 ms delay
    SPI_Write2(0x01, 0x00);         // Clear row 0.
    SPI_Write2(0x02, 0x00);         // Clear row 1.
    SPI_Write2(0x03, 0x00);         // Clear row 2.
    SPI_Write2(0x04, 0x00);         // Clear row 3.
    SPI_Write2(0x05, 0x00);         // Clear row 4.
    SPI_Write2(0x06, 0x00);         // Clear row 5.
    SPI_Write2(0x07, 0x00);         // Clear row 6.
    SPI_Write2(0x08, 0x00);         // Clear row 7.
    SPI_Write2(0x0F, 0x00);         // Disable display test
    wait_ms(500);                   // 500 ms delay
}
void loop ()
{
        if (dValue == true){
            redBuiltIn = 1;
            ngreenBuiltIn = 1;
            nblueBuiltIn = 0;
            wait(0.025);
            }
        else{
            redBuiltIn = 1;
            ngreenBuiltIn = 0;
            nblueBuiltIn = 1;
            wait(0.025);
            }
        LCDscreen.cls();
        LCDscreen.locate(0,0);
        LCDscreen.printf("Max Sound:%ld", maxanalog);
        LCDscreen.locate(0,1);
        LCDscreen.printf("Stop Level:%ld", referancevalue);
        wait (0.3);
}
int main()
{
    int var=0 ;
    LCDscreen.printf("Enter Stop Value(0-100):");
    Init_MAX7219();                 // Initialize the LED controller
    cs = 1;                         // CS initially High
    spi.format(8,0);                // 8-bit format, mode 0,0
    while(var<4) {
        button = keyboard.ReadKey();
        if(button == '\0')
            registered = 1;
        if((button != '\0') && (registered == 1)) {
            if (button=='#') {
                goto escape;
            } 
            else {
                buttonsPressed[var]=button;
                var++;
                LCDscreen.printf("%c", button);
                registered = 0;
            }
        }
    }
    escape:
    sscanf(buttonsPressed, "%d", &referancevalue);
    for (; ;) {
        int analogo = 1000000 * micanalog;
        int analogvalue = (analogo - 700000) / 3000 ;
        dValue = micdigital;
        buzzer = 0;
        for(int i=1; i<9; i++){      // Write first character (8 rows)
            SPI_Write2(i,led1[i-1]);
            }
        loop();
        LCDscreen.cls();
        if (analogvalue > maxanalog){
            maxanalog = analogvalue;
            }
        if (analogvalue > referancevalue){
            wait (1);
            while (1){
                ultrasonicSensor.start();
                maxanalog = 0;
                for(int i=1; i<9; i++){      // Write first character (8 rows)
                    SPI_Write2(i,led2[i-1]);
                    }
                buzzer = 1;
                LCDscreen.cls();
                LCDscreen.locate(0,0);
                distance = ultrasonicSensor.get_dist_cm();
                LCDscreen.printf("Distance:%ld",distance);
                LCDscreen.locate(0,1);
                LCDscreen.printf("Hold your hand!");
                wait (0.1);
                    if(distance < 10) {
                            LCDscreen.cls();
                            LCDscreen.locate(0,0);
                            LCDscreen.printf("Success!");
                            LCDscreen.locate(0,1);
                            LCDscreen.printf("Continuing...");
                            wait (1);
                            break;
                            }
                }
            }
    }
}