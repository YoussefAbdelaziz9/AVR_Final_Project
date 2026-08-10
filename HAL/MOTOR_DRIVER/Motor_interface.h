/*
 * Motor_interface.h
 *
 *  HAL Driver for ZK-5AD Dual DC Motor Driver
 *  Layer  : HAL
 */

#ifndef HAL_MOTOR_MOTOR_INTERFACE_H_
#define HAL_MOTOR_MOTOR_INTERFACE_H_

#include "../../LIB/STD_Types.h"

/* ================= ZK-5AD Pin Mapping ===================== */
/* Right Motor Driver Inputs */
#define MOTOR_RIGHT_PWM_PORT            DIO_PORTD
#define MOTOR_RIGHT_PWM_PIN              PIND5   /* IN1 (OC1A PWM) */
#define MOTOR_RIGHT_IN2_PORT            DIO_PORTD
#define MOTOR_RIGHT_IN2_PIN              PIND2   /* IN2 (Direction) */

/* Left Motor Driver Inputs */
#define MOTOR_LEFT_PWM_PORT             DIO_PORTD
#define MOTOR_LEFT_PWM_PIN               PIND4   /* IN3 (OC1B PWM) */
#define MOTOR_LEFT_IN4_PORT             DIO_PORTD
#define MOTOR_LEFT_IN4_PIN               PIND3   /* IN4 (Direction) */

/* Maximum PWM duty cycle for 8-bit resolution */
#define MOTOR_PWM_MAX_DUTY               255u

typedef enum
{
	MOTOR_FORWARD = 0,
	MOTOR_BACKWARD,
	MOTOR_TURN_LEFT,
	MOTOR_TURN_RIGHT,
	MOTOR_STOP
} Motor_DirectionType;

/* Function Prototypes */
void HMOTOR_voidInit(void);
void HMOTOR_voidSetDirection(Motor_DirectionType A_enumDirection);
void HMOTOR_voidSetSpeed(u8 A_u8SpeedPercent);

#endif /* HAL_MOTOR_MOTOR_INTERFACE_H_ */
