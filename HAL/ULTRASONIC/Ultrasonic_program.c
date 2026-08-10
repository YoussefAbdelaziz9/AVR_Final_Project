/*
 * Ultrasonic_program.c
 *
 *  HAL Driver for HC-SR04 Ultrasonic Distance Sensor
 */

#ifndef F_CPU
#define F_CPU 8000000UL
#endif
#include <util/delay.h>

#include "../../LIB/STD_Types.h"
#include "../../LIB/BIT_Math.h"

#include "../../MCAL/MDIO/DIO_Interface.h"
#include "../../MCAL/MTIMER1/TIMER1_Interface.h"
#include "../../MCAL/MTIMER1/TIMER1_Config.h"     /* for F_Sys */

#include "Ultrasonic_interface.h"

/*==============================================================
 * distance(cm) = ( time(s) * 34300 ) / 2
 *============================================================== */
#define ULTRASONIC_SPEED_OF_SOUND_CM_S     ((f32)34300)

void HULTRASONIC_voidInit(void)
{
	/* Trigger pin as output, idle LOW */
	MDIO_void_SetDir(ULTRASONIC_TRIG_PORT, ULTRASONIC_TRIG_PIN, PIN_OUTPUT);
	MDIO_void_PinWrite(ULTRASONIC_TRIG_PORT, ULTRASONIC_TRIG_PIN, LOW);

	/* Echo pin as input (ICP1) */
	MDIO_void_SetDir(ULTRASONIC_ECHO_PORT, ULTRASONIC_ECHO_PIN, PIN_INPUT);

	/* Start Timer1 so it is running and ready to be used by the ICU */
	MTIMER1_voidTimer1Init();
}

u16 HULTRASONIC_u16GetDistanceCM(void)
{
	u16 L_u16TonTicks;
	f32 L_f32TimeSeconds;
	f32 L_f32DistanceCM;

	/* Reset the counter right before triggering for a clean window */
	MTIMER1_voidSetPreload(0);

	/* 10us Trigger pulse */
	MDIO_void_PinWrite(ULTRASONIC_TRIG_PORT, ULTRASONIC_TRIG_PIN, HIGH);
	_delay_us(10);
	MDIO_void_PinWrite(ULTRASONIC_TRIG_PORT, ULTRASONIC_TRIG_PIN, LOW);

	/* Measure the Echo pulse width (rising -> falling) via Timer1's ICU */
	L_u16TonTicks = MTIMER1_u16TonCalc();

	/* Convert raw timer ticks to seconds using the system frequency.
	 * This assumes Timer1 is running with NoPrescaling (tick = 1/F_Sys s).
	 * If you select a different Timer1Prescaling in TIMER1_Config.h,
	 * update this divisor to match the actual prescaler value in use. */
	L_f32TimeSeconds = (f32)L_u16TonTicks / (f32)F_Sys;

	L_f32DistanceCM = (L_f32TimeSeconds * ULTRASONIC_SPEED_OF_SOUND_CM_S) / 2;

	return (u16)L_f32DistanceCM;
}
