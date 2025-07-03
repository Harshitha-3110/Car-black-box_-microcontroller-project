/*
 * car black box function definition
 */

#include "main.h"
#include <xc.h>

unsigned char clock_reg[3];
char time[7];//hhmmss
char log[11];//hhmmssevsp
signed char pos = -1;//to track no of logs
unsigned char sec,return_time=7,logout_time=5,delay_time=8;
unsigned char *menu[]={"View log","Clear log","Download log","Reset time","Change Password"};
int menu_pos = 0;
unsigned static char log_viewed = 0,log_cleared = 0,log_downloaded = 0;

extern unsigned char long_press,control_flag;
extern char event[3];
void get_time()
{
    clock_reg[0] = read_ds1307(HOUR_ADDR); // HH -> BCD 
    clock_reg[1] = read_ds1307(MIN_ADDR); // MM -> BCD 
    clock_reg[2] = read_ds1307(SEC_ADDR); // SS -> BCD 
    
    //bcd to ascii
    time[0] = ((clock_reg[0] >> 4) & 0x03) + '0';
    time[1] = (clock_reg[0] & 0x0F) + '0';
    
    // MM 
    time[2] = ((clock_reg[1] >> 4) & 0x07) + '0';
    time[3] = (clock_reg[1] & 0x0F) + '0';
    
    // SS
    time[4] = ((clock_reg[2] >> 4) & 0x07) + '0';
    time[5] = (clock_reg[2] & 0x0F) + '0';
    time[6] = '\0';

}
void display_time(void)
{
    get_time();
    clcd_putch(time[0],LINE2(0));
    clcd_putch(time[1],LINE2(1));
    clcd_putch(':',LINE2(2));
    clcd_putch(time[2],LINE2(3));
    clcd_putch(time[3],LINE2(4));
    clcd_putch(':',LINE2(5));
    clcd_putch(time[4],LINE2(6));
    clcd_putch(time[5],LINE2(7));
}
void display_dashboard(unsigned char event[],unsigned char speed)
{
    clcd_print("TIME     E  SP",LINE1(0));
    //display event
    display_time();
    clcd_print(event,LINE2(9));
    //display speed
    clcd_putch(speed/10+'0',LINE2(12));
    clcd_putch(speed%10+'0',LINE2(13));  
}

unsigned char menu_screen(unsigned char key)
{
    TMR2ON = 1;  // Enable Timer2
    static unsigned char last_key = 0;
    static unsigned int press_duration = 0;

    if (key != last_key) {
        __delay_ms(50);  
        last_key = key;
        press_duration = 0;  
    } else {
        press_duration += 50;  // Increment duration if the same key is held
    }

    const unsigned int LONG_PRESS_THRESHOLD = 1000;

    if (long_press && key == SW4) {
        // Trigger actions based on the current menu position
        switch (menu_pos) {
            case 0:  // View Log
                control_flag = VIEW_LOG;
                break;
            case 1:  // Clear Log
                control_flag = CLEAR_LOG;
                break;
            case 2:  // Download Log
                control_flag = DOWNLOAD_LOG;
                break;
            case 3:  // Reset Time
                control_flag = RESET_TIME;
                menu_pos = 0;  // Reset menu position after action
                break;
            case 4:  // Change Password
                control_flag = CHANGE_PASSWORD;
                menu_pos = 0;  // Reset menu position after action
                break;
            default:
                break;
        }
        clear_screen();
        return 0;  
    }

    if (press_duration < LONG_PRESS_THRESHOLD) {
        if (key == SW5 && menu_pos < 4) {  // Move down in the menu
            return_time = 7;
            clear_screen();
            ++menu_pos;
        } else if (key == SW4 && menu_pos > 0) {  // Move up in the menu
            return_time = 7;
            clear_screen();
            --menu_pos;
        }
    }

    if (menu_pos == 4) {  
        clcd_putch('*', LINE2(0));
        clcd_print(menu[menu_pos - 1], LINE1(1));
        clcd_print(menu[menu_pos], LINE2(1));
    } else {  // Display current and next option
        clcd_putch('*', LINE1(0));
        clcd_print(menu[menu_pos], LINE1(1));
        clcd_print(menu[menu_pos + 1], LINE2(1));
    }

    if (return_time == 0) {
        menu_pos = 0;  // Reset menu position
        __delay_ms(2000);  
        return RETURN_BACK;  
    }
   // return 0;  // Default return if no action was taken
}

void reset_time(unsigned char key) 
{
    static unsigned char log_time;
    if(!log_time)
    {
        log_event("ST",0);
        log_time = 1;
    }
    static char blink_flag = 1, select_field = 0;
    
    clcd_print("TIME (HH:MM:SS)", LINE1(0));
    get_time();  // Fetch current time from RTC
    
    // Handle SW5 for switching fields and dashboard long press
    if (key == SW5) {
        __delay_ms(50);
        select_field = (select_field + 1) % 3;  // Cycle fields
        __delay_ms(200);  // Prevent immediate re-trigger   
    }

    if (select_field == 0) { // Blink seconds
        clcd_putch(time[0], LINE2(0));
        clcd_putch(time[1], LINE2(1));
        
        clcd_putch(time[2], LINE2(3));
        clcd_putch(time[3], LINE2(4));
       
        
        if (blink_flag) {
            clcd_putch(time[4], LINE2(6));
            clcd_putch(time[5], LINE2(7));
        } else {
            clcd_putch(' ', LINE2(6));
            clcd_putch(' ', LINE2(7));
        }
    } 
    else if (select_field == 1) { // Blink minutes
        clcd_putch(time[0], LINE2(0));
        clcd_putch(time[1], LINE2(1));
        
        if (blink_flag) {
            clcd_putch(time[2], LINE2(3));
            clcd_putch(time[3], LINE2(4));
        } else {
            clcd_putch(' ', LINE2(3));
            clcd_putch(' ', LINE2(4));
        }
        
        clcd_putch(time[4], LINE2(6));
        clcd_putch(time[5], LINE2(7));
    } 
    else if (select_field == 2) { // Blink hours
        if (blink_flag) {
            clcd_putch(time[0], LINE2(0));
            clcd_putch(time[1], LINE2(1));
        } else {
            clcd_putch(' ', LINE2(0));
            clcd_putch(' ', LINE2(1));
        }
        
        clcd_putch(time[2], LINE2(3));
        clcd_putch(time[3], LINE2(4));

        clcd_putch(time[4], LINE2(6));
        clcd_putch(time[5], LINE2(7));
    }
    clcd_putch(':', LINE2(2));
    clcd_putch(':', LINE2(5));
    
    blink_flag = !blink_flag;
    __delay_ms(500);
    
    if(key == SW4 && long_press)
    {
        clear_screen();
        control_flag = MAIN_MENU;
    }
    
    // Handle SW4 to increment the selected field
     if (key == SW4) {
        if (select_field == 0) { // Increment seconds
            if (time[5] == '9')
            {
                time[5] = '0';
                if (time[4] == '5') 
                {
                    time[4] = '0';
                } else 
                {
                    time[4] += 1;
                }
            } 
            else {
                time[5] += 1;
            }
        } 
        else if (select_field == 1)
        { // Increment minutes
            if (time[3] == '9') {
                time[3] = '0';
                if (time[2] == '5') {
                    time[2] = '0';
                } else {
                    time[2] += 1;
                }
            } else {
                time[3] += 1;
            }
        } 
        else if (select_field == 2) { // Increment hours
            if (time[1] == '9') {
                time[1] = '0';
                if (time[0] == '2' && time[1] == '3') { 
                    time[0] = '0';
                    time[1] = '0';
                } else {
                    time[0] += 1;
                }
            } else {
                time[1] += 1;
            }
        }

        // Update RTC directly with converted BCD values
        write_ds1307(HOUR_ADDR, ((time[0] - '0') << 4) | (time[1] - '0'));
        write_ds1307(MIN_ADDR, ((time[2] - '0') << 4) | (time[3] - '0'));
        write_ds1307(SEC_ADDR, ((time[4] - '0') << 4) | (time[5] - '0'));
    }
    
}

void view_log(unsigned char key)
{ 
    if(!log_viewed)
    {
        log_event("VL", 0);  // Log the view action
        log_viewed = 1; 
    }
    static char count = 0;
    char time[6], ev[3], sp[3];
    unsigned char addr = 0x05;  // Reset starting address
    int i;
   
    if (pos < 0)
    {
        clear_screen();
        clcd_print("No Logs", LINE1(1));
        putchar('\n');
        __delay_ms(2000);
        control_flag = MAIN_MENU;
    }
    else
    {
        if (key == SW5 && count <= (pos ))  // Move to the next log
        {
            count++;
            __delay_ms(200);  // Delay to prevent fast switching
        }
        else if (key == SW4 && count > 0)  // Move to the previous log
        {
            count--;
            __delay_ms(200);  // Delay to prevent fast switching
        }
        else if(long_press && key == SW5)
        {
            clear_screen();
            __delay_ms(100);
            control_flag = DASH_BOARD;
            return ;
        }
        // Calculate the starting address of the current log entry
        addr = 5 + (count * 10);
        clcd_print("# TIME     E  SP", LINE1(0));
    
        clcd_putch(count+'0', LINE2(0));
        // Reading time data from EEPROM
        for (i = 0; i < 6; i++)
        {
            time[i] = read_external_eeprom(addr);
            addr++;
        }
        //time[6]='\0';
        clcd_putch(time[0], LINE2(2));
        clcd_putch(time[1], LINE2(3));
        clcd_putch(':', LINE2(4));
        clcd_putch(time[2], LINE2(5));
        clcd_putch(time[3], LINE2(6));
        clcd_putch(':', LINE2(7));
        clcd_putch(time[4], LINE2(8));
        clcd_putch(time[5], LINE2(9));

        // Reading event data
        ev[0] = read_external_eeprom(addr);
        addr++;
        ev[1] = read_external_eeprom(addr);
        addr++;
        ev[2]='\0';
        clcd_putch(ev[0], LINE2(11));
        clcd_putch(ev[1], LINE2(12));

        // Reading SP data
        sp[0] = read_external_eeprom(addr);
        addr++;
        sp[1] = read_external_eeprom(addr);
        addr++;
        sp[2]='\0';
        clcd_putch(sp[0], LINE2(14));
        clcd_putch(sp[1], LINE2(15));   
    }
}
void change_password(unsigned char key)
{
    static unsigned char i = 0, j = 0, phase = 0;    
    static char new_passwd[5], re_passwd[5];

    if (phase == 0) {  
        clcd_print("Enter new Passwd", LINE1(0));

        if (key == SW4 && i < 4) {
            new_passwd[i] = '1';
            clcd_putch('*', LINE2(i));
            i++;
            return_time = 5;
        }
        else if (key == SW5 && i < 4) {
            new_passwd[i] = '0';
            clcd_putch('*', LINE2(i));
            i++;
            return_time = 5;
        }
        if (i == 4) {  
            clear_screen();
            phase = 1;
            i = 0; 
            key = 0;
        }
    }
        if (phase == 1) {  
        clcd_print("Retype Passwd", LINE1(0));

        if (key == SW4 && j < 4) {
            re_passwd[j] = '1';
            clcd_putch('*', LINE2(j));
            j++;
            return_time = 5;
        }
        else if (key == SW5 && j < 4) {
            re_passwd[j] = '0';
            clcd_putch('*', LINE2(j));
            j++;
            return_time = 5;
        }

        if (j == 4) {  
            clear_screen();
            if (strncmp(new_passwd, re_passwd, 4) == 0) {  
                clcd_print("Password changed", LINE1(0));
                clcd_print("Successfully", LINE2(1));
                new_passwd[4] = '\0';  
                str_write_external_eeprom(0x00, new_passwd); // Store new password
                strcpy(event,"CP");
                log_event(event,0);
                control_flag = MAIN_MENU;  // Return to dashboard
            } else {  
                clcd_print("Passwd mismatch", LINE1(0));
            }
            __delay_ms(2000);  
             phase = 0;  // Reset to the initial phase
            i = 0;
            j = 0;
            clear_screen();
        }
    }
}
void clear_log(unsigned char key)
{
    pos = -1;
    clcd_print("Logs cleared",LINE1(1));
    __delay_ms(3000);
    control_flag = MAIN_MENU;
     __delay_ms(2000);
  if(!log_cleared)
    {
        log_event("CL", 0); 
        log_cleared = 1; 
    }
     if(key == SW5 && long_press)
         control_flag = DASH_BOARD;
}

void download_log(unsigned char key)
{
    if(!log_downloaded)
    {
        log_event("DL", 0);  // Log the view action
        log_downloaded = 1; 
    }
    unsigned char addr;
    static char count = 0;  // Tracks the current log entry to download
    char i;
    char time[6], ev[3], sp[3];
    
    // Check if no logs are available
    if (pos == -1) {
        puts("No logs");
        menu_pos = 0;
        control_flag = MAIN_MENU;
        return;  // Exit function if no logs
    }
    else if (count <= (pos))
    {
        addr = 0x05 + (count * 10);  // Calculate the starting address of the current log
        
        putchar(count+'0');
        putchar(':');
        putchar(' ');

        // Reading and transmitting time data from EEPROM
        for (i = 0; i < 6; i++)
        {
            time[i] = read_external_eeprom(addr++);
        }

        putchar(time[0]);
        putchar(time[1]);
        putchar(':');
        putchar(time[2]);
        putchar(time[3]);
        putchar(':');
        putchar(time[4]);
        putchar(time[5]);
        putchar(' ');

        // Reading and transmitting event data
        ev[0] = read_external_eeprom(addr++);
        ev[1] = read_external_eeprom(addr++);
        ev[2] = '\0'; 
        puts(ev);
        putchar(' ');
        
        // Reading and transmitting speed data
        sp[0] = read_external_eeprom(addr++);
        sp[1] = read_external_eeprom(addr++);
        sp[2] = '\0'; 
        puts(sp);

        putchar('\n');  

        count++;  // Move to the next log entry
    }   
    else
    {
        // Reset count when all logs are downloaded
        count = 0;
        menu_pos = 0;
        control_flag = MAIN_MENU;
    }
}

void log_event_eeprom()
{
    char addr = 0x05;
    pos++;
    if(pos >= 10)
    {
        pos = 0;
    }
    addr = pos*10 + 5;
    str_write_external_eeprom(addr,log);
   // pos++;
}

unsigned char login_screen(unsigned char key, unsigned char reset_flag)
{
    static char user_passwd[4];
    static unsigned char i;
    static unsigned char attempt_rem ;
    
    if(reset_flag == RESET_PASSWORD)
    {
        user_passwd[0] = '\0';
        user_passwd[1] = '\0';
        user_passwd[2] = '\0';
        user_passwd[3] = '\0';
        i=0;
        attempt_rem = 3;
        key = ALL_RELEASED;
        return_time = 6;
    }
    
    if(return_time == 0)
    {
        return RETURN_BACK; //return to dashboard screen
    }
    if(key == SW4 && i < 4)
    {
        user_passwd[i] = '1';
        i++;
        return_time = 5;
        clcd_putch('*',LINE2(i+4));
    }
    else if(key == SW5 && i < 4)
    {
        user_passwd[i] = '0';
        i++;
        return_time = 5;
        clcd_putch('*',LINE2(i+4));
    }
    if(i == 4)
    {
        unsigned char spasswd[4];
        for(i=0;i<4;i++)
        {
        spasswd[i] = read_external_eeprom(i);
        }
        if(strncmp(user_passwd,spasswd,4) == 0)
        {
            clear_screen();
            clcd_print("Login Success",LINE1(1));
            clcd_write(DISP_ON_AND_CURSOR_OFF, INST_MODE);
            __delay_ms(2000);
            TMR2ON = 0;
            return LOGIN_SUCCESS; 
        }
        else
        {
            attempt_rem--;
            if(attempt_rem == 0)
            {
                clear_screen();
                clcd_write(DISP_ON_AND_CURSOR_OFF, INST_MODE);
                //__delay_ms(2000);
                clcd_print("You are blocked",LINE1(0));
                clcd_print("Wait for ",LINE2(0));
                clcd_print("secs",LINE2(12));
                sec = 60;
                while(sec != 0)
                {
                    clcd_putch(sec/10 + '0',LINE2(9));
                    clcd_putch(sec%10 + '0',LINE2(10));
                }
                attempt_rem = 3; 
            }
            else
            {
                clear_screen();
                clcd_write(DISP_ON_AND_CURSOR_OFF, INST_MODE);
                //__delay_ms(2000);
                clcd_print("Wrong password",LINE1(0));
                clcd_putch(attempt_rem+'0',LINE2(0));
                clcd_print("attempts left",LINE2(2));
                __delay_ms(3000);
            }
            
            clear_screen();
            clcd_print("Enter password",LINE1(1));
            i=0;
            return_time = 5;
            clcd_write(LINE2(4),INST_MODE);
            clcd_write(DISP_ON_AND_CURSOR_ON, INST_MODE);
            __delay_us(100);
        }
    }
}

void log_event(unsigned char event[],unsigned char speed)
{
    //copy time event and speed to log array
    strncpy(log,time,6);
    strncpy(&log[6],event,2);
    
    log[8]=speed/10 + '0';
    log[9]=speed%10 + '0';
    log[10]='\0';
    log_event_eeprom();
}

void clear_screen()
{
    clcd_write(CLEAR_DISP_SCREEN, INST_MODE);
    __delay_us(500);
}

