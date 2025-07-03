/* 
 * File:   car_black_box.h
 * Author: Harshitha
 *
 * Created on 21 October, 2024, 10:10 PM
 */

#ifndef CAR_BLACK_BOX_H
#define	CAR_BLACK_BOX_H

void display_dashboard(unsigned char event[],unsigned char speed);
void log_event(unsigned char event[],unsigned char speed);
void clear_screen(void);
unsigned char login_screen(unsigned char key, unsigned char reset_flag);
unsigned char menu_screen(unsigned char key);

void view_log(unsigned char key);
void clear_log(unsigned char key);
void download_log(unsigned char key);
void reset_time(unsigned char key);
void change_password(unsigned char key);
//void download_log();

#endif	/* CAR_BLACK_BOX_H */

