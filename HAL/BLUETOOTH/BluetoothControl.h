#ifndef BLUETOOTHCONTROL_H_
#define BLUETOOTHCONTROL_H_

#include "../../LIB/STD_Types.h"

#define BTC_MANUAL_SPEED_PERCENT    100

/* Direction Commands sent by the App */
#define BTC_CMD_FORWARD             'W'
#define BTC_CMD_BACKWARD            'X'
#define BTC_CMD_LEFT                'Q'
#define BTC_CMD_RIGHT               'E'
#define BTC_CMD_STOP                'S'

/* Dedicated Mode Buttons */
#define BTC_CMD_AUTONOMOUS_MODE     '2'  /* Button 2 = Autonomous */
#define BTC_CMD_MANUAL_MODE         '3'  /* Button 3 = Manual */

typedef enum
{
    BTC_MODE_MANUAL = 0,
    BTC_MODE_AUTONOMOUS
} BTC_ModeType;

void HBTC_voidInit(void);
void HBTC_voidExecuteCommand(u8 A_u8Command);
BTC_ModeType HBTC_enumGetMode(void);

#endif /* BLUETOOTHCONTROL_H_ */
