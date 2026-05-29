/*
 * File:   microoven.c
 * Author: dell
 *
 * Created on 20 February, 2025, 11:34 AM
 */


#include <xc.h>
#include "microoven.h"
#include "clcd.h"
#include "matrix_keypad.h"
#include "main.h"
#include "timers.h"

unsigned char sec, min, pre_heat_time;
extern unsigned char operational_flag;

void  power_on_screen(void)
{
    for(unsigned int i = 0; i < 16 ; i++)
    {
        clcd_putch( BAR, (unsigned char)LINE1(i));
    }
    clcd_print("Powering ON", LINE2(2));
    clcd_print("Microwave Oven", LINE3(1));
    for(unsigned int i = 0; i < 16 ; i++)
    {
        clcd_putch( BAR, (unsigned char)LINE4(i));
    }
    
    __delay_ms(5000);
}

void clear_screen(void)
{
    clcd_write(CLEAR_DISP_SCREEN, INST_MODE);
    __delay_us(500);
}

void display_menu_screen(void)
{
   clcd_print("1.Micro", LINE1(0));
   clcd_print("2.Grill",LINE2(0));
   clcd_print("3.Convection", LINE3(0));
   clcd_print("4.Start", LINE4(0));
}



/*SET TIME (MM:SS)
TIME- mm:ss
*:CLEAR   #:ENTER */
void set_time(unsigned char key, unsigned char reset_flag)
{
    static unsigned char  blink_pos = 0, key_count = 0;
    
    if(reset_flag == RESET_MODE)
    {
        blink_pos = 0;
        key_count = 0;
        key = ALL_RELEASED;
        min = 0;
        sec = 0;
        reset_flag = RESET_NOTHING;
        
    }
    clcd_print("SET TIME (MM:SS)", LINE1(0));
    clcd_print("TIME -",LINE2(0));
    clcd_print("*:CLEAR  #:ENTER", LINE4(0));
    
  
  
    // The Matrix Keypad keys 0 to 9 are used to enter time.
    if( key != '*' && key != '#' && key != ALL_RELEASED)
    {
       key_count ++;
       if(key_count <= 2) // update sec
       {
          sec = sec * 10 + key ; // 3 + 0 * 10// 4 + 3 * 10
          blink_pos = 0; // blink sec field
       }
       else if( key_count <= 4) //update min
       {
           min = min * 10 + key ;
           blink_pos = 1; // blink min field
       }
    }
    // The KEY * is used to clear entered time.
    else if( key == '*')
    {
        if(blink_pos) // editing min field
        {
           min = 0;
           key_count = 2;
        }
        else
        {
           sec = 0;
           key_count = 0;
        }
    }
    // The KEY # is used to start microwave oven with entered time.
    else if( key == '#')
    {// turn on the fan
        FAN = 1;
        // start down counting time
        TMR2ON = 1;
        // switch to the display time screen
        operational_flag = DISPLAY_TIME; 
        clear_screen();
    } 
    /* The Secs field should blink indicating the field to be changed */
    // to convert min and sec into ascii value to display on clcd
    if(blink_pos == 0)
    {
        clcd_putch(' ', LINE2(9));
        clcd_putch(' ', LINE2(10));
    }
    else
    {
         clcd_putch(' ', LINE2(6));
        clcd_putch(' ', LINE2(7));
    }
     for(unsigned char wait = 50;wait--;);
    clcd_putch( (sec/10 + '0'), LINE2(9));
    clcd_putch( (sec%10 + '0'), LINE2(10));
    clcd_putch( ':' , LINE2(8));
    clcd_putch( (min/10 + '0'), LINE2(6));
    clcd_putch( (min%10 + '0'), LINE2(7));
}
void time_display(void)
{
    // display time and the options
    clcd_print("TIME = ", LINE1(1));
   clcd_putch( (sec/10 + '0'), LINE1(12));
    clcd_putch( (sec%10 + '0'), LINE1(13));
    clcd_putch( ':' , LINE1(11));
    clcd_putch( (min/10 + '0'), LINE1(9));
    clcd_putch( (min%10 + '0'), LINE1(10));
    clcd_print("4.START/RESUME", LINE2(1));
    clcd_print("5.PAUSE", LINE3(1));
    clcd_print("6.STOP", LINE4(1));
    
    if(min == 0 && sec == 0)
    {
        clear_screen();
        // display message cooking completed
        TMR2ON = 0;
        FAN = 0;
        clcd_print("TIME UP!!!", LINE2(4));
        clcd_print("Enjoy your meal", LINE3(0));
        
        // indicate with buzzer
        BUZZER = 1;
        __delay_ms(1000);
        BUZZER = 0;
        //switch back to menu screen
        clear_screen();
        operational_flag = MENU_SCREEN;
    }
    
}

void set_temp(unsigned char key, unsigned char reset_flag)
{
    static  unsigned char temp = 0, key_count = 0;
    if(reset_flag == RESET_MODE)
    {
       temp = 0;
       key_count = 0;
       key = ALL_RELEASED;
    }
    
    clcd_print("SET TEMP <*C>", LINE1(0));
    clcd_print("TEMP -",LINE2(0));
    clcd_print("*:CLEAR  #:ENTER", LINE4(0));
    // blinking the temp to indicate we are reading the temp
    clcd_putch( ' ', LINE2(8));
    clcd_putch( ' ', LINE2(9));
    clcd_putch( ' ', LINE2(10));
    for(unsigned char wait = 50;wait--;);
    
    // convert decimal temp into ascii format
    clcd_putch( (temp /100 + '0'), LINE2(8));
    clcd_putch( ((temp /10 ) % 10 + '0'), LINE2(9));
    clcd_putch( (temp % 10 + '0'), LINE2(10));
    
    //The Matrix Keypad 0 to 9 are used to enter temperature
    if( key != '*' && key != '#' && key != ALL_RELEASED)
    {
        if(key_count < 3)
        {
            temp = temp * 10 + key;
            key_count++;
        }
    }
    else if(key == '*') // The KEY * is used to clear entered temperature
    
    {
        temp = 0;
        key_count = 0;
    }
    else if(key == '#') // The KEY # is used to confirm entered temperature
    {
        if(temp > 180)
            temp = 180;
        // implement pre heat screen
        clear_screen();
        clcd_print("Pre Heating ", LINE1(2));
        clcd_print("Time Rem :", LINE3(0));
        clcd_print("sec", LINE3(13));
        pre_heat_time = 60;
        TMR2ON = 1;
        
        //display Pre heat screentill pre_heat_time is 0
        while(pre_heat_time != 0)
        {
           //decimal to ascii to display it on clcd
            clcd_putch( (pre_heat_time /100 + '0'), LINE3(10));
            clcd_putch( ((pre_heat_time /10) % 10 + '0'), LINE3(11));
            clcd_putch( (pre_heat_time % 10 + '0'), LINE3(12));
        }
       // turn on the timer and change the operational_flag
        TMR2ON = 0;
        clear_screen();
        operational_flag = MICRO_MODE;
    }
        
}
void heat_food(void)
    {
        // start cooking with 30 sec
        sec = 30;
        min = 0;
        FAN = 1;
        TMR2ON =1;
        operational_flag = DISPLAY_TIME;
    }