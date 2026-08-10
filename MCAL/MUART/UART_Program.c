/*
 * UART_Program.c
 */
#include "../../LIB/STD_Types.h"
#include "../../LIB/BIT_Math.h"
#include "UART_Register.h"
#include "UART_Config.h"
#include "UART_Private.h"
#include "UART_Interface.h"

/* Define SYS_FREQ from build-system F_CPU if not defined elsewhere */
#ifndef SYS_FREQ
#ifdef F_CPU
    #define SYS_FREQ F_CPU
#else
    #define SYS_FREQ 8000000UL
#endif
#endif

/* Local NULL definition if not defined in STD_Types.h */
#ifndef NULL
#define NULL ((void *)0)
#endif

void MUART_voidUartInit(void)
{
	u16 Local_u16BaudRate = 0;
	u8 Local_u8UcsrcValue = (1 << URSEL); /* URSEL must be 1 to write to UCSRC */

	/* 1. Setting Baud Rate */
#if UART_SPEED == NORMAL_SPEED
	Local_u16BaudRate = (u16)(((u32)SYS_FREQ / (16UL * (u32)UART_BAUD_RATE)) - 1UL);
	UBRRL = (u8)Local_u16BaudRate;
	UBRRH = (u8)(Local_u16BaudRate >> 8);

#elif UART_SPEED == DOUBLE_SPEED
	set_bit(UCSRA, U2X);
	Local_u16BaudRate = (u16)(((u32)SYS_FREQ / (8UL * (u32)UART_BAUD_RATE)) - 1UL);
	UBRRL = (u8)Local_u16BaudRate;
	UBRRH = (u8)(Local_u16BaudRate >> 8);
#endif

	/* 2. Enable TX & RX */
	set_bit(UCSRB, RXEN);
	set_bit(UCSRB, TXEN);

	/* 3. Setting Parity Mode */
#if UART_PARITY_MODE == DISABLE
	/* UPM0 = 0, UPM1 = 0 */
#elif UART_PARITY_MODE == EVEN_PARITY
	Local_u8UcsrcValue |= (1 << UPM1);
#elif UART_PARITY_MODE == ODD_PARITY
	Local_u8UcsrcValue |= (1 << UPM0) | (1 << UPM1);
#endif

	/* 4. Setting Stop Bits */
#if UART_STOP_BITS == ONE_STOP_BIT
	/* USBS = 0 */
#elif UART_STOP_BITS == TWO_STOP_BIT
	Local_u8UcsrcValue |= (1 << USBS);
#endif

	/* 5. Select Data Bits Size */
#if UART_DATA_SIZE == FIVE_BITS
	clear_bit(UCSRB, UCSZ2);
#elif UART_DATA_SIZE == SIX_BITS
	Local_u8UcsrcValue |= (1 << UCSZ0);
	clear_bit(UCSRB, UCSZ2);
#elif UART_DATA_SIZE == SEVEN_BITS
	Local_u8UcsrcValue |= (1 << UCSZ1);
	clear_bit(UCSRB, UCSZ2);
#elif UART_DATA_SIZE == EIGHT_BITS
	Local_u8UcsrcValue |= (1 << UCSZ0) | (1 << UCSZ1);
	clear_bit(UCSRB, UCSZ2);
#elif UART_DATA_SIZE == NINE_BITS
	Local_u8UcsrcValue |= (1 << UCSZ0) | (1 << UCSZ1);
	set_bit(UCSRB, UCSZ2);
#endif

	/* Write configuration value to UCSRC register in a single operation */
	UCSRC = Local_u8UcsrcValue;
}

void MUART_voidUartSend(u8 A_u8Data)
{
	/* Wait until transmit buffer is empty */
	while ((read_bit(UCSRA, UDRE)) == 0)
	{

	}
	UDR = A_u8Data;
}

u8 MUART_u8UartRecieve(void)
{
	/* Wait until receive is complete */
	while ((read_bit(UCSRA, RXC)) == 0)
	{

	}
	return UDR;
}

u8 MUART_u8DataAvailable(void)
{
	return (u8)read_bit(UCSRA, RXC);
}

void MUART_voidUartSendString(u8 *A_PString)
{
	if (A_PString != NULL)
	{
		while ((*A_PString) != '\0')
		{
			MUART_voidUartSend(*A_PString);
			A_PString++;
		}
	}
}
