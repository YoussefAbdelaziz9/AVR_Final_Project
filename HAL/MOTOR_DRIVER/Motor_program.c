/*
 * Motor_program.c
 *
 * HAL Driver for ZK-5AD Dual DC Motor Driver
 * Designed for ATmega32 @ 8MHz
 */

#include "../../LIB/STD_Types.h"
#include "../../LIB/BIT_Math.h"

#include "../../MCAL/MDIO/DIO_Interface.h"
#include "../../MCAL/MTIMER1/TIMER1_Interface.h"

#include "Motor_interface.h"

static u8  GS_u8CurrentSpeedPercent = 70u;
static Motor_DirectionType GS_enumCurrentDirection = MOTOR_STOP;

void HMOTOR_voidInit(void)
{
	/* Configure Direction and PWM Pins as Output */
	MDIO_void_SetDir(MOTOR_RIGHT_PWM_PORT, MOTOR_RIGHT_PWM_PIN, PIN_OUTPUT); /* IN1 (PD5 - OC1A) */
	MDIO_void_SetDir(MOTOR_RIGHT_IN2_PORT, MOTOR_RIGHT_IN2_PIN, PIN_OUTPUT); /* IN2 (PD2)        */

	MDIO_void_SetDir(MOTOR_LEFT_PWM_PORT,  MOTOR_LEFT_PWM_PIN,  PIN_OUTPUT); /* IN3 (PD4 - OC1B) */
	MDIO_void_SetDir(MOTOR_LEFT_IN4_PORT,  MOTOR_LEFT_IN4_PIN,  PIN_OUTPUT); /* IN4 (PD3)        */

	/* Initialize Timer1 for Fast PWM generation */
	MTIMER1_voidTimer1Init();

	/* Initial state: Stopped */
	HMOTOR_voidSetDirection(MOTOR_STOP);
}

void HMOTOR_voidSetSpeed(u8 A_u8SpeedPercent)
{
	if(A_u8SpeedPercent > 100u)
	{
		A_u8SpeedPercent = 100u;
	}

	GS_u8CurrentSpeedPercent = A_u8SpeedPercent;

	/* Re-apply current direction with updated speed */
	HMOTOR_voidSetDirection(GS_enumCurrentDirection);
}

void HMOTOR_voidSetDirection(Motor_DirectionType A_enumDirection)
{
	u16 L_u16TargetDuty = (u16)(((u32)GS_u8CurrentSpeedPercent * MOTOR_PWM_MAX_DUTY) / 100u);
	GS_enumCurrentDirection = A_enumDirection;

	switch(A_enumDirection)
	{
		case MOTOR_FORWARD:
			/* Right Motor: IN1 = PWM, IN2 = LOW */
			MDIO_void_PinWrite(MOTOR_RIGHT_IN2_PORT, MOTOR_RIGHT_IN2_PIN, LOW);
			MTIMER1_voidSetOCR1A(L_u16TargetDuty);

			/* Left Motor: IN3 = PWM, IN4 = LOW */
			MDIO_void_PinWrite(MOTOR_LEFT_IN4_PORT, MOTOR_LEFT_IN4_PIN, LOW);
			MTIMER1_voidSetOCR1B(L_u16TargetDuty);
			break;

		case MOTOR_BACKWARD:
			/* Right Motor: IN1 = LOW, IN2 = HIGH */
			MTIMER1_voidSetOCR1A(0);
			MDIO_void_PinWrite(MOTOR_RIGHT_IN2_PORT, MOTOR_RIGHT_IN2_PIN, HIGH);

			/* Left Motor: IN3 = LOW, IN4 = HIGH */
			MTIMER1_voidSetOCR1B(0);
			MDIO_void_PinWrite(MOTOR_LEFT_IN4_PORT, MOTOR_LEFT_IN4_PIN, HIGH);
			break;

		case MOTOR_TURN_LEFT:
			/* Right Motor Forward, Left Motor Off */
			MDIO_void_PinWrite(MOTOR_RIGHT_IN2_PORT, MOTOR_RIGHT_IN2_PIN, LOW);
			MTIMER1_voidSetOCR1A(L_u16TargetDuty);

			MDIO_void_PinWrite(MOTOR_LEFT_IN4_PORT, MOTOR_LEFT_IN4_PIN, LOW);
			MTIMER1_voidSetOCR1B(0);
			break;

		case MOTOR_TURN_RIGHT:
			/* Right Motor Off, Left Motor Forward */
			MDIO_void_PinWrite(MOTOR_RIGHT_IN2_PORT, MOTOR_RIGHT_IN2_PIN, LOW);
			MTIMER1_voidSetOCR1A(0);

			MDIO_void_PinWrite(MOTOR_LEFT_IN4_PORT, MOTOR_LEFT_IN4_PIN, LOW);
			MTIMER1_voidSetOCR1B(L_u16TargetDuty);
			break;

		case MOTOR_STOP:
		default:
			MTIMER1_voidSetOCR1A(0);
			MTIMER1_voidSetOCR1B(0);
			MDIO_void_PinWrite(MOTOR_RIGHT_IN2_PORT, MOTOR_RIGHT_IN2_PIN, LOW);
			MDIO_void_PinWrite(MOTOR_LEFT_IN4_PORT,  MOTOR_LEFT_IN4_PIN,  LOW);
			break;
	}
}
