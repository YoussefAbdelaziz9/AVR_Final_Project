/*
 * Bluetooth_interface.h
 *
 *  HAL Driver for HC-05 Bluetooth Module
 *  Layer  : HAL
 *  Built entirely on top of : MCAL/MUART
 */

#ifndef HAL_BLUETOOTH_BLUETOOTH_INTERFACE_H_
#define HAL_BLUETOOTH_BLUETOOTH_INTERFACE_H_

#include "../../LIB/STD_Types.h"

/*==============================================================
 *                    Configuration Options
 *==============================================================
 * NOTE: Baud rate, parity, stop bits and data-bit width are all
 * configured in your MCAL/MUART/UART_Config.h (compile-time), since
 * MUART_voidUartInit() takes no parameters and reads from there.
 * HC-05 modules ship at 9600 baud by default (AT mode is 38400 on
 * most boards) - make sure UART_BAUD_RATE in UART_Config.h matches
 * whatever mode your module is currently in.
 *============================================================== */

/* Character that marks the end of an incoming string (adjust to
 * match what your HC-05 / sending app actually terminates lines with) */
#define BLUETOOTH_RX_TERMINATOR        '\n'

/*==============================================================
 *                      Function Prototypes
 *============================================================== */

/*
 * Description : Initializes the UART peripheral (via MUART_voidUartInit)
 *               for communication with the HC-05 module.
 */
void HBLUETOOTH_voidInit(void);

/*
 * Description : Blocks until one character is received from the module
 *               and returns it.
 */
u8 HBLUETOOTH_u8ReceiveChar(void);

/*
 * Description : Blocks and reads characters into A_pu8Buffer until
 *               BLUETOOTH_RX_TERMINATOR is received or A_u8MaxLength-1
 *               characters have been stored, then null-terminates the
 *               buffer. A_u8MaxLength is the total size of the buffer
 *               (including space for the null terminator).
 */
void HBLUETOOTH_voidReceiveString(u8 *A_pu8Buffer, u8 A_u8MaxLength);

/*
 * Description : Sends a single byte back to the module/phone.
 */
void HBLUETOOTH_voidSendByte(u8 A_u8Data);

/*
 * Description : Sends a null-terminated string back to the module/phone.
 */
void HBLUETOOTH_voidSendString(u8 *A_pu8String);

#endif /* HAL_BLUETOOTH_BLUETOOTH_INTERFACE_H_ */
