/*
 * File:   main.c
 * Author: Harshitha
 *
 * Created on 21 October, 2024, 9:42 AM
 */

#include <xc.h>
#include "main.h"

#pragma config WDTE = OFF // Watchdog Timer Enable bit (WDT disabled)

unsigned char control_flag = DASH_BOARD; 
char event[3] = "ON";

static void init_config(void) {
    //write initialization code here
   //initialize i2c
    init_i2c(100000);
    //initialize RTC
    init_ds1307();
    //initialize adc
    init_adc();
    //initialize clcd
    init_clcd();
    //initialize dkp
    init_digital_keypad();
    //initialize timer2
    init_timer2();
    //initialize UART
    init_uart(9600);
    puts("LOGS:\n\r");
   
    GIE = 1;
    PEIE = 1;
    
}
unsigned char long_press;
void main(void) {
    
    unsigned char speed = 0, key,reset_flag;
    //char event[3] = "ON";
    char *gear[]={"GR","GN","G1","G2","G3","G4"};
    unsigned char gr=0;
    init_config();
    log_event(event,speed);
    str_write_external_eeprom(0x00,"1010");
    unsigned int delay=0;
    while (1) {
        
        speed = read_adc()/10.33;
        
        key = read_digital_keypad(STATE);
        __delay_us(1000);
        while(1){
        unsigned char key_level = read_digital_keypad(LEVEL);
        //for(int delay = 300;delay--;);
         if(key_level != ALL_RELEASED )
        {
           if (++delay > 4500)
        {
            delay = 0;       // Reset delay after detection
            long_press = 1;
            break;// Long press detected
        } 
        }
        else if (key_level == ALL_RELEASED)
        {
        delay = 0;
        long_press = 0;
        break;// Reset delay if key released early
        }
       
        }
        if(key == SW1)
        {
            strcpy(event,"C ");
            log_event(event,speed);
        }
        else if(key == SW2 && gr < 6)
        {
            strcpy(event,gear[gr]); 
            gr++;
            log_event(event,speed);
        }
        else if(key == SW3 && gr > 0)
        {
            gr--;
            strcpy(event,gear[gr]);
            log_event(event,speed);
        }
        else if((key == SW4 || key == SW5) && control_flag == DASH_BOARD)
        {
            control_flag = LOGIN_SCREEN;
            clear_screen();
            clcd_print("Enter Password",LINE1(1));
            clcd_write(LINE2(4),INST_MODE);
            clcd_write(DISP_ON_AND_CURSOR_ON, INST_MODE);
            __delay_us(100);
            reset_flag = RESET_PASSWORD;
            /* ON only during login screen*/
            TMR2ON = 1;
        }
        switch(control_flag)
        {
            case DASH_BOARD:
                display_dashboard(event,speed);
                break;
            case LOGIN_SCREEN:
                switch(login_screen(key,reset_flag))
                {
                    case RETURN_BACK:
                        control_flag = DASH_BOARD;
                        TMR2ON = 0;
                        clear_screen();
                        clcd_write(DISP_ON_AND_CURSOR_OFF, INST_MODE);
                        __delay_us(100);
                        break;
                    case LOGIN_SUCCESS:
                        control_flag = MAIN_MENU;
                        //TMR2ON = 0;
                        clear_screen();
                        clcd_write(DISP_ON_AND_CURSOR_OFF, INST_MODE);
                        __delay_us(100);
                        break;
                }
                break;
            case MAIN_MENU:
                switch(menu_screen(key))
                {
                    case RETURN_BACK:
                        control_flag = DASH_BOARD;
                        TMR2ON = 0;
                        clear_screen();
                }
                        break;
            case VIEW_LOG:
                        view_log(key);
                        break;
            case CLEAR_LOG:
                  clear_log(key);
                    clear_screen();
                    break;
                
            case DOWNLOAD_LOG:
               download_log(key);
                break;
            case RESET_TIME:
                reset_time(key);
                break;
            case CHANGE_PASSWORD:
                change_password(key);
                break;
            }
        
        reset_flag = RESET_NOTHING;
    }
    return;
}
