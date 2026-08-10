/*
 * LineFollower_program.c
 *
 *  HAL Driver for IR Array Line Follower Module
 */

#include "../../LIB/STD_Types.h"
#include "../../LIB/BIT_Math.h"

#include "../../MCAL/MDIO/DIO_Interface.h"
#include "../../MCAL/MADC/ADC_Interface.h"

#include "../LINEFOLLOWER/LineFollower_interface.h"

#if LINEFOLLOWER_MODE == LINEFOLLOWER_DIGITAL_MODE

static const u8 G_au8SensorPorts[LINEFOLLOWER_NUM_SENSORS] = LINEFOLLOWER_DIGITAL_PORTS;
static const u8 G_au8SensorPins[LINEFOLLOWER_NUM_SENSORS]  = LINEFOLLOWER_DIGITAL_PINS;

void HLINEFOLLOWER_voidInit(void)
{
	u8 L_u8Index;
	for(L_u8Index = 0; L_u8Index < LINEFOLLOWER_NUM_SENSORS; L_u8Index++)
	{
		MDIO_void_SetDir(G_au8SensorPorts[L_u8Index], G_au8SensorPins[L_u8Index], PIN_INPUT);
	}
}

u8 HLINEFOLLOWER_u8ReadSensor(u8 A_u8SensorIndex)
{
	u8 L_u8PinValue;
	u8 L_u8Result = 0;

	if(A_u8SensorIndex < LINEFOLLOWER_NUM_SENSORS)
	{
		L_u8PinValue = MDIO_u8_PinRead(G_au8SensorPorts[A_u8SensorIndex], G_au8SensorPins[A_u8SensorIndex]);
		L_u8Result = (L_u8PinValue == LINEFOLLOWER_LINE_DETECTED_LEVEL) ? 1 : 0;
	}

	return L_u8Result;
}

#elif LINEFOLLOWER_MODE == LINEFOLLOWER_ANALOG_MODE

void HLINEFOLLOWER_voidInit(void)
{
	/* Initializes the ADC using the single channel currently configured
	 * in MCAL/MADC/ADC_Config.h (see limitation note in the interface). */
	MADC_voidInit();
}

u8 HLINEFOLLOWER_u8ReadSensor(u8 A_u8SensorIndex)
{
	u16 L_u16AdcValue;
	u8  L_u8Result = 0;

	(void)A_u8SensorIndex; /* MADC currently exposes only one fixed channel */

	MADC_voidStartConv();
	L_u16AdcValue = MADC_u16ReadOut();

	L_u8Result = (L_u16AdcValue >= LINEFOLLOWER_ANALOG_THRESHOLD) ? 1 : 0;

	return L_u8Result;
}

#endif

LineFollower_PositionType HLINEFOLLOWER_enumGetPosition(void)
{
	u8   L_u8Index;
	u8   L_u8SensorState;
	u8   L_u8AnyDetected = 0;
	s16  L_s16WeightedSum = 0;
	LineFollower_PositionType L_enumPosition;

	for(L_u8Index = 0; L_u8Index < LINEFOLLOWER_NUM_SENSORS; L_u8Index++)
	{
		L_u8SensorState = HLINEFOLLOWER_u8ReadSensor(L_u8Index);
		if(L_u8SensorState == 1)
		{
			L_u8AnyDetected = 1;
			L_s16WeightedSum += ((s16)L_u8Index - (s16)LINEFOLLOWER_CENTER_INDEX);
		}
	}

	if(L_u8AnyDetected == 0)
	{
		L_enumPosition = LINEFOLLOWER_OUT_OF_TRACK;
	}
	else if(L_s16WeightedSum < 0)
	{
		L_enumPosition = LINEFOLLOWER_ON_LEFT;
	}
	else if(L_s16WeightedSum > 0)
	{
		L_enumPosition = LINEFOLLOWER_ON_RIGHT;
	}
	else
	{
		L_enumPosition = LINEFOLLOWER_ON_CENTER;
	}

	return L_enumPosition;
}
