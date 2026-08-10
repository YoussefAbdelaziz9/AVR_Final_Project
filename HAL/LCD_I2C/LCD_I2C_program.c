/*
 * LCD_I2C_program.c
 *
 *  HAL Driver for 16x2 / 20x4 LCD via PCF8574 I2C Backpack
 */

#ifndef F_CPU
#define F_CPU 8000000UL
#endif
#include <util/delay.h>

#include "../../LIB/STD_Types.h"
#include "../../LIB/BIT_Math.h"

#include "../../MCAL/MI2C/T2C_int.h"

#include "LCD_I2C_interface.h"

/*==============================================================
 *                  Private Helper Functions
 *============================================================== */

/*
 * Sends one raw byte (the full PCF8574 port value) to the expander,
 * using only the attached MI2C/TWI driver for the transaction.
 */
static void LCD_voidI2CWriteByte(u8 A_u8PortValue)
{
	MTWI_voidMasterSendStartCondition();
	MTWI_voidMasterSendAddress((u8)(LCD_I2C_SLAVE_ADDRESS << 1)); /* SLA + Write */
	MTWI_voidMasterSendData(A_u8PortValue);
	MTWI_voidMasterSendStopCondition();
}

/*
 * Latches one 4-bit nibble into the LCD by pulsing the Enable line.
 * A_u8Nibble must already be positioned in the upper 4 bits (e.g. 0x30).
 * Backlight is kept ON; RW is always left cleared (Write mode only).
 */
static void LCD_voidWriteNibble(u8 A_u8Nibble, u8 A_u8IsData)
{
	u8 L_u8PortValue = (u8)(A_u8Nibble & 0xF0);

	if(A_u8IsData == 1)
	{
		set_bit(L_u8PortValue, LCD_I2C_RS_BIT);
	}
	set_bit(L_u8PortValue, LCD_I2C_BACKLIGHT_BIT);

	/* Enable pulse: High then Low latches the nibble */
	set_bit(L_u8PortValue, LCD_I2C_EN_BIT);
	LCD_voidI2CWriteByte(L_u8PortValue);
	_delay_us(1);

	clear_bit(L_u8PortValue, LCD_I2C_EN_BIT);
	LCD_voidI2CWriteByte(L_u8PortValue);
	_delay_us(50);
}

/*
 * Sends a full byte (command or data) as two 4-bit nibbles.
 */
static void LCD_voidWriteByte(u8 A_u8Data, u8 A_u8IsData)
{
	LCD_voidWriteNibble((u8)(A_u8Data & 0xF0), A_u8IsData);
	LCD_voidWriteNibble((u8)(A_u8Data << 4) & 0xF0, A_u8IsData);
}

/*==============================================================
 *                      Public API
 *============================================================== */

void LCD_voidInit(void)
{
	/* Configure the TWI/I2C bit rate */
	MTWI_voidMasterInt(LCD_I2C_SCL_FREQUENCY);

	/* Wait for the LCD's internal power-on reset to finish */
	_delay_ms(50);

	/* Force the LCD into 4-bit mode (HD44780 standard wake-up sequence) */
	LCD_voidWriteNibble(0x30, 0);
	_delay_ms(5);
	LCD_voidWriteNibble(0x30, 0);
	_delay_us(150);
	LCD_voidWriteNibble(0x30, 0);
	_delay_us(150);
	LCD_voidWriteNibble(0x20, 0); /* Switch to 4-bit interface */
	_delay_us(150);

	LCD_voidSendCommand(0x28); /* Function Set: 4-bit, 2-line, 5x8 dots */
	LCD_voidSendCommand(0x08); /* Display OFF */
	LCD_voidClear();           /* Clear Display */
	LCD_voidSendCommand(0x06); /* Entry Mode: increment cursor, no shift */
	LCD_voidSendCommand(0x0C); /* Display ON, Cursor OFF, Blink OFF */
}

void LCD_voidSendCommand(u8 A_u8Command)
{
	LCD_voidWriteByte(A_u8Command, 0);

	/* Clear Display / Return Home need extra settling time */
	if((A_u8Command == 0x01) || (A_u8Command == 0x02))
	{
		_delay_ms(2);
	}
}

void LCD_voidSendChar(u8 A_u8Data)
{
	LCD_voidWriteByte(A_u8Data, 1);
}

void LCD_voidSendString(u8 *A_pu8String)
{
	while(*A_pu8String != '\0')
	{
		LCD_voidSendChar(*A_pu8String);
		A_pu8String++;
	}
}

void LCD_voidSetCursor(u8 A_u8Row, u8 A_u8Col)
{
	u8 L_u8Address;

	switch(A_u8Row)
	{
	case 0: L_u8Address = (u8)(0x00 + A_u8Col); break;
	case 1: L_u8Address = (u8)(0x40 + A_u8Col); break;
	case 2: L_u8Address = (u8)(0x14 + A_u8Col); break; /* 20x4 only */
	case 3: L_u8Address = (u8)(0x54 + A_u8Col); break; /* 20x4 only */
	default: L_u8Address = (u8)(0x00 + A_u8Col); break;
	}

	LCD_voidSendCommand((u8)(0x80 | L_u8Address)); /* Set DDRAM address */
}

void LCD_voidClear(void)
{
	LCD_voidSendCommand(0x01);
}
