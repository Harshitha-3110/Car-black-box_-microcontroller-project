/* 
 * File:   external_eeprom.h
 * Author: Harshitha
 *
 * Created on 25 October, 2024, 12:27 PM
 */

#ifndef EXTERNAL_EEPROM_H
#define	EXTERNAL_EEPROM_H

#define SLAVE_WRITE_EEPROM             0b10100000 // 0xA0
#define SLAVE_READ_EEPROM              0b10100001 // 0xA1


unsigned char read_external_eeprom(unsigned char addr);
void write_external_eeprom(unsigned char addr, unsigned char data);
void str_write_external_eeprom(unsigned char addr, char *data);

#endif	/* EXTERNAL_EEPROM_H */

