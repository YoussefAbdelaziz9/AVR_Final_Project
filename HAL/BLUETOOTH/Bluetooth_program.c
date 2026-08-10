#include "../../LIB/STD_Types.h"
#include "../../LIB/BIT_Math.h"

#include "../../MCAL/MUART/UART_Interface.h"
#include "../MOTOR_DRIVER/Motor_interface.h"
#include "../LCD_I2C/LCD_I2C_interface.h"
#include "../../APP/Ultrasonic_Poll.h"

#include "BluetoothControl.h"

static BTC_ModeType G_enumMode = BTC_MODE_MANUAL;

static void BTC_voidUpdateDisplay(const char* A_pcModeStr)
{
    LCD_voidClear();
    LCD_voidSetCursor(0, 0);
    LCD_voidSendString((u8*)"Mode: ");
    LCD_voidSendString((u8*)A_pcModeStr);
}

void HBTC_voidInit(void)
{
    MUART_voidUartInit();
    HMOTOR_voidInit();
    LCD_voidInit();

    HMOTOR_voidSetDirection(MOTOR_STOP);
    G_enumMode = BTC_MODE_MANUAL;
    BTC_voidUpdateDisplay("MANUAL");
}

void HBTC_voidExecuteCommand(u8 A_u8Command)
{
    /* Ignore whitespace / framing characters */
    if (A_u8Command == '\r' || A_u8Command == '\n' || A_u8Command == ' ')
    {
        return;
    }

    switch (A_u8Command)
    {
    case BTC_CMD_AUTONOMOUS_MODE: /* '2' */
        HMOTOR_voidSetDirection(MOTOR_STOP);
        G_enumMode = BTC_MODE_AUTONOMOUS;
        BTC_voidUpdateDisplay("AUTONOMOUS");
        break;

    case BTC_CMD_MANUAL_MODE: /* '3' */
        HMOTOR_voidSetDirection(MOTOR_STOP);
        G_enumMode = BTC_MODE_MANUAL;
        BTC_voidUpdateDisplay("MANUAL");
        break;

    case BTC_CMD_FORWARD: /* 'W' */
        if (G_enumMode == BTC_MODE_MANUAL)
        {
            /* Single non-blocking read check for obstacle */
            u16 dist = US_u16GetDistanceCM();

            if ((dist >= 1u) && (dist <= OBSTACLE_DISTANCE_CM))
            {
                HMOTOR_voidSetDirection(MOTOR_STOP);
            }
            else
            {
                HMOTOR_voidSetDirection(MOTOR_FORWARD);
                HMOTOR_voidSetSpeed(80);
            }
        }
        break;

    case BTC_CMD_BACKWARD: /* 'X' */
        if (G_enumMode == BTC_MODE_MANUAL)
        {
            HMOTOR_voidSetDirection(MOTOR_BACKWARD);
            HMOTOR_voidSetSpeed(80);
        }
        break;

    case BTC_CMD_LEFT: /* 'Q' */
        if (G_enumMode == BTC_MODE_MANUAL)
        {
            HMOTOR_voidSetDirection(MOTOR_TURN_LEFT);
            HMOTOR_voidSetSpeed(80);
        }
        break;

    case BTC_CMD_RIGHT: /* 'E' */
        if (G_enumMode == BTC_MODE_MANUAL)
        {
            HMOTOR_voidSetDirection(MOTOR_TURN_RIGHT);
            HMOTOR_voidSetSpeed(80);
        }
        break;

    case BTC_CMD_STOP: /* 'S' */
        if (G_enumMode == BTC_MODE_MANUAL)
        {
            HMOTOR_voidSetDirection(MOTOR_STOP);
        }
        break;

    default:
        break;
    }
}

BTC_ModeType HBTC_enumGetMode(void)
{
    return G_enumMode;
}
