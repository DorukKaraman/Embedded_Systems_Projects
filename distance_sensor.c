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
DigitalOut greenBuiltIn(LED2);
DigitalOut blueBuiltIn(LED3);
DigitalOut greenBreadboard(PTD2);
PwmOut redBreadboard(PTD3);
//variables needed
char button;
int registered = 1;
char buttonsPressed[4] = {0,0,0,0}; //accepts 3 character inputs + # char
int previousValue=0;
//function to lit up Freedom's LEDs and manage LCD screen value
void loop ()
{
        //for Freedom's lights
        if (previousValue > ultrasonicSensor.get_dist_cm()){ //item is moving away
            redBuiltIn = 0;
            greenBuiltIn = 0;
            blueBuiltIn = 1;
            wait(0.025);
            }
        else if (previousValue < ultrasonicSensor.get_dist_cm()){ //item is coming near
            redBuiltIn = 1;
            greenBuiltIn = 1;
            blueBuiltIn = 0;
            wait(0.025);
            }
        else if (previousValue == ultrasonicSensor.get_dist_cm()){ //other times
            redBuiltIn = 1;
            greenBuiltIn = 1;
            blueBuiltIn = 1;
            wait(0.025);
            }        
        //for LCD screen  
        previousValue = ultrasonicSensor.get_dist_cm(); 
        LCDscreen.cls();
        LCDscreen.locate(0,0);
        LCDscreen.printf("Distance:%ld",ultrasonicSensor.get_dist_cm());
}
int main()
{
    LCDscreen.printf("Input Dist.:");
    int var=0; 
    //keyboard loop to get input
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
    //variables for main void
    int distance;
    float oneoutofthree, twooutofthree;
    sscanf(buttonsPressed, "%d", &distance);
    oneoutofthree = distance/3;
    twooutofthree = distance*2/3;
    for (; ;) { //continuous loop for red and green lights
        ultrasonicSensor.start();
        wait(0.15);       
        if (ultrasonicSensor.get_dist_cm() > distance) { //no light on
            greenBreadboard = 0;
            redBreadboard = 0;
            wait(0.1);
            loop();
            }
        else if ((ultrasonicSensor.get_dist_cm() > twooutofthree)&&(ultrasonicSensor.get_dist_cm() <= distance)) { // 1>x>2/3 green light
            greenBreadboard = 1;
            redBreadboard = 0;
            wait(0.1);
            loop();
            }
            else if ((ultrasonicSensor.get_dist_cm() <= twooutofthree)&&(ultrasonicSensor.get_dist_cm() > oneoutofthree)) { //2/3>x>1/3 blinking red light
            greenBreadboard=0;
            redBreadboard= 1;
            wait(0.1);
            loop();
            redBreadboard= 0.8;
            wait(0.1);
            loop();
            redBreadboard= 0.6;
            wait(0.1);
            loop();
            redBreadboard= 0.4;
            wait(0.1);
            loop();
            redBreadboard= 0.2;
            wait(0.1);
            loop();
            redBreadboard= 0;
            wait(0.1);
            loop();
            redBreadboard= 0.2;
            wait(0.1);
            loop();
            redBreadboard= 0.4;
            wait(0.1);
            loop();
            redBreadboard= 0.6;
            wait(0.1);
            loop();
            redBreadboard= 0.8;
            wait(0.1);
            loop();
            redBreadboard= 1;
            wait(0.1);
            loop();
            }
        else if (ultrasonicSensor.get_dist_cm() <= oneoutofthree) { //1/3>x red permanent
            greenBreadboard = 0;
            redBreadboard = 1;
            wait(0.1);
            loop();
            }
    }
}