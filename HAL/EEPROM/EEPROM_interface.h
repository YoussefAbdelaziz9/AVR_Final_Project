/*
 * EEPROM_interface.h
 *
 *  HAL Driver for External EEPROM (24C08 / 24C16) via I2C
 *  Layer  : HAL
 *  Built entirely on top of : MCAL/MI2C
 */

#ifndef HAL_EEPROM_EEPROM_INTERFACE_H_
#define HAL_EEPROM_EEPROM_INTERFACE_H_

#include "../../LIB/STD_Types.h"

/*==============================================================
 *                    Configuration Options
 *============================================================== */

/* Select the EEPROM chip in use - this decides how many of the memory
 * address's high bits get folded into the I2C device-address byte,
 * since neither chip has a full 16-bit word-address pin/byte. */
#define EEPROM_TYPE_24C08               0   /* 1 KB,  10-bit address -> 2 bits in device byte */
#define EEPROM_TYPE_24C16               1   /* 2 KB,  11-bit address -> 3 bits in device byte */

#define EEPROM_TYPE                     EEPROM_TYPE_24C08

/* 24Cxx family base 7-bit device address (1010 xxx), already
 * placed in the upper 7 bits ready for the Write-bit (bit0 = 0) */
#define EEPROM_DEVICE_ADDRESS           0xA0

/* I2C bus speed, passed to MTWI_voidMasterInt() */
#define EEPROM_I2C_SCL_FREQUENCY        100000UL

/* Internal write-cycle time the EEPROM needs after each byte write
 * before it will ACK a new transaction (see your datasheet, typically
 * 5-10 ms) */
#define EEPROM_WRITE_CYCLE_TIME_MS      10

/*==============================================================
 *                      Function Prototypes
 *============================================================== */

/*
 * Description : Configures the TWI bit rate (via MTWI_voidMasterInt).
 */
void HEEPROM_voidInit(void);

/*
 * Description : Writes a single byte to the given memory address, then
 *               blocks for EEPROM_WRITE_CYCLE_TIME_MS to let the
 *               internal write cycle finish before returning.
 */
void HEEPROM_voidWriteByte(u16 A_u16MemAddress, u8 A_u8Data);

/*
 * Description : Reads and returns a single byte from the given memory
 *               address (random-read sequence: dummy write, repeated
 *               start, then read with NACK).
 */
u8 HEEPROM_u8ReadByte(u16 A_u16MemAddress);

#endif /* HAL_EEPROM_EEPROM_INTERFACE_H_ */
