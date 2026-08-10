#include <avr/io.h>
#include "../LIB/STD_Types.h"
#include "../LIB/BIT_Math.h"

#include "../MCAL/MDIO/DIO_Interface.h"
#include "../MCAL/MUART/UART_Interface.h"
#include "../HAL/BLUETOOTH/BluetoothControl.h"
#include "../APP/LineFollower.h"

int main(void)
{
    u8 u8ReceivedCmd = 0;

    /* Initialize Bluetooth, LCD, Motors, and Line Follower Hardware */
    HBTC_voidInit();
    LineFollower_voidInit();

    while (1)
    {
        /* Non-blocking UART check: Bit 7 (RXC) of UCSRA indicates received byte */
        if ((UCSRA & (1 << 7)) != 0)
        {
            u8ReceivedCmd = UDR;

            if (u8ReceivedCmd != 0)
            {
                HBTC_voidExecuteCommand(u8ReceivedCmd);
                u8ReceivedCmd = 0; /* Reset command buffer immediately */
            }
        }

        /* Continuous execution for Autonomous Line Follower mode */
        if (HBTC_enumGetMode() == BTC_MODE_AUTONOMOUS)
        {
            LineFollower_voidRun();
        }
    }

    return 0;
}
