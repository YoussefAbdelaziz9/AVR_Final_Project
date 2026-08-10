/*
 * EEPROM_program.c
 *
 *  HAL Driver for External EEPROM (24C08 / 24C16) via I2C
 */

#ifndef F_CPU
#define F_CPU 8000000UL
#endif
#include <util/delay.h>

#include "../../LIB/STD_Types.h"
#include "../../LIB/BIT_Math.h"

#include "../../MCAL/MI2C/T2C_int.h"

#include "EEPROM_interface.h"

/*==============================================================
 *                  Private Helper Functions
 *============================================================== */

/*
 * Builds the I2C device-address byte (Write mode, bit0 = 0), folding
 * the memory address's high bits into it as required by the 24C08 /
 * 24C16 addressing scheme.
 */
static u8 HEEPROM_u8BuildControlByte(u16 A_u16MemAddress)
{
	u8 L_u8ControlByte = EEPROM_DEVICE_ADDRESS;

#if EEPROM_TYPE == EEPROM_TYPE_24C08
	L_u8ControlByte |= (u8)(((A_u16MemAddress >> 8) & 0x03) << 1);
#elif EEPROM_TYPE == EEPROM_TYPE_24C16
	L_u8ControlByte |= (u8)(((A_u16MemAddress >> 8) & 0x07) << 1);
#endif

	return L_u8ControlByte;
}

/*==============================================================
 *                      Public API
 *============================================================== */

void HEEPROM_voidInit(void)
{
	MTWI_voidMasterInt(EEPROM_I2C_SCL_FREQUENCY);
}

void HEEPROM_voidWriteByte(u16 A_u16MemAddress, u8 A_u8Data)
{
	u8 L_u8ControlByte = HEEPROM_u8BuildControlByte(A_u16MemAddress);

	MTWI_voidMasterSendStartCondition();
	MTWI_voidMasterSendAddress(L_u8ControlByte);
	MTWI_voidMasterSendData((u8)(A_u16MemAddress & 0xFF));
	MTWI_voidMasterSendData(A_u8Data);
	MTWI_voidMasterSendStopCondition();

	/* Let the EEPROM finish its internal write cycle */
	_delay_ms(EEPROM_WRITE_CYCLE_TIME_MS);
}

u8 HEEPROM_u8ReadByte(u16 A_u16MemAddress)
{
	u8 L_u8ControlByte = HEEPROM_u8BuildControlByte(A_u16MemAddress);
	u8 L_u8Data;

	/* Dummy write to set the internal address pointer */
	MTWI_voidMasterSendStartCondition();
	MTWI_voidMasterSendAddress(L_u8ControlByte);
	MTWI_voidMasterSendData((u8)(A_u16MemAddress & 0xFF));

	/* Repeated start, then switch to Read mode */
	MTWI_voidMasterSendRepetedStartCondition();
	MTWI_voidMasterSendAddressToRead((u8)(L_u8ControlByte | 0x01));

	/* Single byte -> NACK it so the slave knows to stop after this byte */
	L_u8Data = MTWI_voidMasterReadDataWithNACK();

	MTWI_voidMasterSendStopCondition();

	return L_u8Data;
}
