/*
 * T2C_prog.c
 *
 *  Created on: Aug 9, 2022
 *      Author: mohammed ramadan
 */

#include "../../LIB/STD_Types.h"
#include "../../LIB/BIT_Math.h"

#include "../MI2C/T2C_conf.h"
#include "../MI2C/T2C_int.h"
#include "../MI2C/T2C_private.h"
#include "../MI2C/T2C_register.h"

#ifndef F_CPU
#define F_CPU 8000000UL
#endif

#include <util/delay.h>

void MTWI_voidMasterInt(u32 A_u32Scl)
{
#if PRESCALAR == 1
	TWSR = 0;  /* TWPS0 = 0, TWPS1 = 0 */
	#define POWER_VAL  0
#elif PRESCALAR == 4
	TWSR = 1;  /* TWPS0 = 0, TWPS1 = 1 */
	#define POWER_VAL  1
#elif PRESCALAR == 16
	TWSR = 2;  /* TWPS0 = 1, TWPS1 = 0 */
	#define POWER_VAL  2
#elif PRESCALAR == 64
	TWSR = 3;  /* TWPS0 = 1, TWPS1 = 1 */
	#define POWER_VAL  3
#else
	#error "select correct options of PRESCALAR"
#endif

	/* Optimized bit-shift replaced pow() to avoid floating-point math overhead */
	TWBR = (u8)(((F_CPU / A_u32Scl) - 16UL) / (2UL * (1UL << (2 * POWER_VAL))));
}

void MTWI_voidMasterSendStartCondition(void)
{
	/* Set enable bit, enable start condition, clear interrupt flag */
	TWCR = (1 << TWINT) | (1 << TWEN) | (1 << TWSTA);

	/* Wait for TWINT flag set in TWCR Register */
	while ((read_bit(TWCR, TWINT)) == 0);

	/* Check value of TWI Status Register */
	while ((TWSR & 0xF8) != START_CONDITION_HAS_BEEN_TRANSMITTED);
}

void MTWI_voidMasterSendRepetedStartCondition(void)
{
	/* Set enable bit, enable start condition, clear interrupt flag */
	TWCR = (1 << TWINT) | (1 << TWEN) | (1 << TWSTA);

	/* Wait for TWINT flag set in TWCR Register */
	while ((read_bit(TWCR, TWINT)) == 0);

	/* Check value of TWI Status Register */
	while ((TWSR & 0xF8) != REPETED_START_CONDITION_HAS_BEEN_TRANSMITTED);
}

void MTWI_voidMasterSendAddress(u8 A_u8Address)
{
	/* Store address in data register */
	TWDR = A_u8Address;

	/* Clear TWINT bit in TWCR to start transmission of address */
	TWCR = (1 << TWINT) | (1 << TWEN);

	/* Wait for TWINT flag set in TWCR Register */
	while ((read_bit(TWCR, TWINT)) == 0);

	/* SLA+write has been transmitted and ACK has been received */
	while ((TWSR & 0xF8) != SLAVE_ADDRESS_HAS_BEEN_TRANSMITTED);
}

void MTWI_voidMasterSendAddressToRead(u8 A_u8Address)
{
	/* Store address in data register */
	TWDR = A_u8Address;

	/* Clear TWINT bit in TWCR to start transmission of address */
	TWCR = (1 << TWINT) | (1 << TWEN);

	/* Wait for TWINT flag set in TWCR Register */
	while ((read_bit(TWCR, TWINT)) == 0);

	/* SLA+read has been transmitted and ACK has been received */
	while ((TWSR & 0xF8) != SLAVE_ADDRESS_AND_READ_HAS_BEEN_TRANSMITTED);
}

void MTWI_voidMasterSendData(u8 A_u8Data)
{
	/* Store data in data register */
	TWDR = A_u8Data;

	/* Clear TWINT bit in TWCR to start transmission of data */
	TWCR = (1 << TWINT) | (1 << TWEN);

	/* Wait for TWINT flag set in TWCR Register */
	while ((read_bit(TWCR, TWINT)) == 0);

	/* Data has been transmitted and ACK has been received */
	while ((TWSR & 0xF8) != DATA_AND_ACK_HAS_BEEN_TRANSMITTED);
}

u8 MTWI_voidMasterReadData(void)
{
	/* Clear TWINT bit in TWCR with ACK enabled */
	TWCR = (1 << TWINT) | (1 << TWEN) | (1 << TWEA);

	/* Wait for TWINT flag set in TWCR Register */
	while ((read_bit(TWCR, TWINT)) == 0);

	/* Data has been received and ACK has been returned */
	while ((TWSR & 0xF8) != DATA_READ_AND_ACK_HAS_BEEN_TRANSMITTED);

	return TWDR;
}

u8 MTWI_voidMasterReadDataWithNACK(void)
{
	/* Clear TWINT bit in TWCR without ACK (NACK) */
	TWCR = (1 << TWINT) | (1 << TWEN);

	/* Wait for TWINT flag set in TWCR Register */
	while ((read_bit(TWCR, TWINT)) == 0);

	/* Data has been received and NACK has been returned */
	while ((TWSR & 0xF8) != DATA_READ_AND_NACK_HAS_BEEN_TRANSMITTED);

	return TWDR;
}

void MTWI_voidMasterSendStopCondition(void)
{
	/* Set enable bit, enable stop condition, clear interrupt flag */
	TWCR = (1 << TWINT) | (1 << TWEN) | (1 << TWSTO);
}

void MTWI_voidSlaveSetAddress(u8 A_u8Address)
{
	/* Store address in address register */
	TWAR = A_u8Address;
}

u8 MTWI_voidSlaveReadData(void)
{
	/* Enable TWI, Enable ACK, Clear Flag */
	TWCR = (1 << TWINT) | (1 << TWEN) | (1 << TWEA);

	/* Wait to finish */
	while ((read_bit(TWCR, TWINT)) == 0);

	/* Own SLA+W has been received and ACK has been returned */
	while ((TWSR & 0xF8) != SLAVE_ADDRESS_HAS_BEEN_RESEVED);

	/* Enable TWI, Enable ACK, Clear Flag */
	TWCR = (1 << TWINT) | (1 << TWEN) | (1 << TWEA);

	/* Wait to finish */
	while ((read_bit(TWCR, TWINT)) == 0);

	/* Data has been received and ACK has been returned */
	while ((TWSR & 0xF8) != DATA_AND_ACK_HAS_BEEN_RESEVED);

	/* Return received data */
	return TWDR;
}
