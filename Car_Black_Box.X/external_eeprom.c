/*
 * File:   external_eeprom.c
 * Author: Harshitha
 *
 * Created on 25 October, 2024, 12:11 PM
 */
#include <xc.h>
#include"i2c.h"
#include "external_eeprom.h"

/*To read from external eeprom*/
unsigned char read_external_eeprom(unsigned char addr)
{
    unsigned char data;
    
    i2c_start();
    i2c_write(SLAVE_WRITE_EEPROM);
    i2c_write(addr);
    i2c_rep_start();
    i2c_write(SLAVE_READ_EEPROM);
    data = i2c_read(0);
    i2c_stop();
    
    return data;
}

void write_external_eeprom(unsigned char addr, unsigned char data) // SEc_ADDR, data
{
    i2c_start();
    i2c_write(SLAVE_WRITE_EEPROM);
    i2c_write(addr);
    i2c_write(data);
    i2c_stop();
}

void str_write_external_eeprom(unsigned char addr, char *data)
{
    while(*data)
    {
        write_external_eeprom(addr,*data);
        data++;
        addr++;
    }
}