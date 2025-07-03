/* 
 * File:   main.h
 * Author: Harshitha
 *
 * Created on 21 October, 2024, 10:31 AM
 */

#ifndef MAIN_H
#define	MAIN_H

#include "adc.h"
#include "clcd.h"
#include "digital_keypad.h"
#include "ds1307.h"
#include "i2c.h"
#include "car_black_box.h"
#include "external_eeprom.h"
#include "timers.h"
#include "uart.h"
#include <string.h>

#define DASH_BOARD      0x00
#define LOGIN_SCREEN    0x01
#define MAIN_MENU       0x02
#define VIEW_LOG        0x03
#define CLEAR_LOG       0x04
#define DOWNLOAD_LOG    0x05
#define RESET_TIME      0x06
#define CHANGE_PASSWORD 0x07

#define RESET_PASSWORD      0x10
#define RESET_NOTHING       0x20
#define RETURN_BACK         0x30
#define LOGIN_SUCCESS       0x40


#endif	/* MAIN_H */

