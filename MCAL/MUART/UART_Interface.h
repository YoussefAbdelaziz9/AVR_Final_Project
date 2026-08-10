#ifndef UART_INTERFACE_H_
#define UART_INTERFACE_H_

#include "../../LIB/STD_TYPES.h"

/* Speed Modes */
#define NORMAL_SPEED    0
#define DOUBLE_SPEED    1

/* Clock Modes */
#define ASYNCHRONOUS    0
#define SYNCHRONOUS     1

/* Parity Modes */
#define DISABLE         0
#define EVEN_PARITY     2
#define ODD_PARITY      3

/* Stop Bits */
#define ONE_STOP_BIT    0
#define TWO_STOP_BIT    1

/* Character Sizes */
#define FIVE_BITS       0
#define SIX_BITS        1
#define SEVEN_BITS      2
#define EIGHT_BITS      3
#define NINE_BITS       7

/* Function Prototypes */
void MUART_voidInit(void);
void MUART_voidTransmitByte(u8 copy_u8Data);
u8   MUART_u8ReceiveByte(void);
void MUART_voidTransmitString(const char *copy_ptrString);

#endif /* UART_INTERFACE_H_ */
