/*
 * Encoder_program.c
 *
 *  HAL Driver for Rotary Encoder (Speed/Distance Sensor)
 */

#include "../../LIB/STD_Types.h"
#include "../../LIB/BIT_Math.h"

#include "../../MCAL/MDIO/DIO_Interface.h"
#include "../../MCAL/MEXTI/EXTI_Interface.h"

#include "Encoder_interface.h"

/*==============================================================
 *                      Internal State
 *============================================================== */
static volatile s32 G_s32PulseCount = 0;
static volatile Encoder_DirectionType G_enumLastDirection = ENCODER_DIR_CW;

/*==============================================================
 *                  Private Helper Functions
 *============================================================== */

/*
 * ISR registered with the MEXTI callback API. Runs on every Rising
 * edge of the encoder's pulse signal: reads the direction pin and
 * updates the running signed pulse count accordingly.
 */
static void HENCODER_voidPulseISR(void)
{
	u8 L_u8DirLevel = MDIO_u8_PinRead(ENCODER_DIR_PORT, ENCODER_DIR_PIN);

	if(L_u8DirLevel == ENCODER_DIR_CW_LEVEL)
	{
		G_s32PulseCount++;
		G_enumLastDirection = ENCODER_DIR_CW;
	}
	else
	{
		G_s32PulseCount--;
		G_enumLastDirection = ENCODER_DIR_CCW;
	}
}

/*==============================================================
 *                      Public API
 *============================================================== */

void HENCODER_voidInit(void)
{
	/* Direction pin as input */
	MDIO_void_SetDir(ENCODER_DIR_PORT, ENCODER_DIR_PIN, PIN_INPUT);

	/* Apply the trigger-mode configuration from EXTI_Config.h to all
	 * EXTI lines, then register our ISR and enable the selected line */
	MEXTI_voidExtInit();

#if ENCODER_EXTI_CHANNEL == EXTI_EXTI0
	MEXTI_voidExt0CallBack(HENCODER_voidPulseISR);
#elif ENCODER_EXTI_CHANNEL == EXTI_EXTI1
	MEXTI_voidExt1CallBack(HENCODER_voidPulseISR);
#elif ENCODER_EXTI_CHANNEL == EXTI_EXTI2
	MEXTI_voidExt2CallBack(HENCODER_voidPulseISR);
#endif

	MEXTI_voidExtEnable(ENCODER_EXTI_CHANNEL);
}

void HENCODER_voidReset(void)
{
	G_s32PulseCount = 0;
}

s32 HENCODER_s32GetPulseCount(void)
{
	return G_s32PulseCount;
}

Encoder_DirectionType HENCODER_enumGetDirection(void)
{
	return G_enumLastDirection;
}

f32 HENCODER_f32GetRPM(u32 A_u32ElapsedTimeMS)
{
	static s32 L_s32LastCount = 0;
	s32 L_s32CurrentCount;
	s32 L_s32DeltaPulses;
	f32 L_f32Rpm = 0;

	if(A_u32ElapsedTimeMS > 0)
	{
		L_s32CurrentCount = G_s32PulseCount;
		L_s32DeltaPulses  = L_s32CurrentCount - L_s32LastCount;
		L_s32LastCount    = L_s32CurrentCount;

		/* revolutions = deltaPulses / PPR ; RPM = revolutions * (60000 / elapsed_ms) */
		L_f32Rpm = ((f32)L_s32DeltaPulses / (f32)ENCODER_PULSES_PER_REV)
				 * (ENCODER_MS_PER_MINUTE / (f32)A_u32ElapsedTimeMS);
	}

	return L_f32Rpm;
}

f32 HENCODER_f32GetSpeedCmPerSec(u32 A_u32ElapsedTimeMS)
{
	static s32 L_s32LastCount = 0;
	s32 L_s32CurrentCount;
	s32 L_s32DeltaPulses;
	f32 L_f32Revolutions;
	f32 L_f32Circumference;
	f32 L_f32DistanceCM;
	f32 L_f32SpeedCmPerSec = 0;

	if(A_u32ElapsedTimeMS > 0)
	{
		L_s32CurrentCount = G_s32PulseCount;
		L_s32DeltaPulses  = L_s32CurrentCount - L_s32LastCount;
		L_s32LastCount    = L_s32CurrentCount;

		L_f32Circumference = ENCODER_PI * ENCODER_WHEEL_DIAMETER_CM;
		L_f32Revolutions    = (f32)L_s32DeltaPulses / (f32)ENCODER_PULSES_PER_REV;
		L_f32DistanceCM     = L_f32Revolutions * L_f32Circumference;

		/* speed = distance / time(seconds) */
		L_f32SpeedCmPerSec = L_f32DistanceCM / ((f32)A_u32ElapsedTimeMS / (f32)1000);
	}

	return L_f32SpeedCmPerSec;
}

u32 HENCODER_u32GetDistanceCM(void)
{
	s32 L_s32AbsCount = G_s32PulseCount;
	f32 L_f32Circumference;
	f32 L_f32Revolutions;
	f32 L_f32DistanceCM;

	if(L_s32AbsCount < 0)
	{
		L_s32AbsCount = -L_s32AbsCount;
	}

	L_f32Circumference = ENCODER_PI * ENCODER_WHEEL_DIAMETER_CM;
	L_f32Revolutions    = (f32)L_s32AbsCount / (f32)ENCODER_PULSES_PER_REV;
	L_f32DistanceCM     = L_f32Revolutions * L_f32Circumference;

	return (u32)L_f32DistanceCM;
}
