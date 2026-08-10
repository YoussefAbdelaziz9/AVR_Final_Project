#ifndef UART_CONFIG_H_
#define UART_CONFIG_H_

/* UART Clock Mode Options: ASYNCHRONOUS, SYNCHRONOUS */
#define UART_CLK_MODE       ASYNCHRONOUS

/* UART Speed Options: NORMAL_SPEED, DOUBLE_SPEED */
#define UART_SPEED          NORMAL_SPEED

/* System Baud Rate Configuration */
#define UART_BAUD_RATE      9600UL

/* Parity Options: DISABLE, EVEN_PARITY, ODD_PARITY */
#define UART_PARITY_MODE    DISABLE

/* Stop Bit Options: ONE_STOP_BIT, TWO_STOP_BIT */
#define UART_STOP_BITS      ONE_STOP_BIT

/* Data Character Size: FIVE_BITS, SIX_BITS, SEVEN_BITS, EIGHT_BITS, NINE_BITS */
#define UART_DATA_SIZE      EIGHT_BITS

#endif /* UART_CONFIG_H_ */
