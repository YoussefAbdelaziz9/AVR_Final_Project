/*
 * Encoder_interface.h
 *
 *  HAL Driver for Rotary Encoder (Speed/Distance Sensor)
 *  Layer  : HAL
 *  Built entirely on top of : MCAL/MEXTI and MCAL/MDIO
 */

#ifndef HAL_ENCODER_ENCODER_INTERFACE_H_
#define HAL_ENCODER_ENCODER_INTERFACE_H_

#include "../../LIB/STD_Types.h"

/*==============================================================
 *                    Configuration Options
 *==============================================================
 * Select which EXTI line the encoder's pulse output is wired to.
 * Options: EXTI_EXTI0, EXTI_EXTI1, EXTI_EXTI2
 *
 * IMPORTANT: this driver counts on the RISING edge. The MEXTI driver
 * only exposes trigger-edge selection at compile time, so you must
 * ALSO set the matching macro in MCAL/MEXTI/EXTI_Config.h to
 * EXTI_RisingEdge for whichever line you pick below, e.g.:
 *     #define EXTI0_TriggerMode   EXTI_RisingEdge
 * (Your current EXTI_Config.h has all three lines set to
 * EXTI_FallingEdge, which will not match this driver until changed.)
 *============================================================== */
#define ENCODER_EXTI_CHANNEL           EXTI_EXTI0

/*--------------------------------------------------------------
 * Direction pin: read at the moment of every pulse edge to know
 * which way the shaft is turning.
 *------------------------------------------------------------*/
#define ENCODER_DIR_PORT               DIO_PORTA
#define ENCODER_DIR_PIN                PINA1

/* Logic level read on ENCODER_DIR_PIN that means Clockwise rotation */
#define ENCODER_DIR_CW_LEVEL           HIGH

/*--------------------------------------------------------------
 * Mechanical parameters, used for RPM / speed / distance calculations
 *------------------------------------------------------------*/
/* Encoder pulses generated per one full shaft revolution */
#define ENCODER_PULSES_PER_REV         20

/* Wheel diameter in cm, used for linear speed / distance calculations */
#define ENCODER_WHEEL_DIAMETER_CM      ((f32)6.5)

/*==============================================================
 *                  Internal-Use-Only Definitions
 *==============================================================
 * Used only inside Encoder_program.c - not meant to be called or
 * relied upon from outside this driver.
 *============================================================== */
#define ENCODER_PI                     ((f32)3.14159)
#define ENCODER_MS_PER_MINUTE          ((f32)60000)

/*==============================================================
 *                      Rotation Direction
 *============================================================== */
typedef enum
{
	ENCODER_DIR_CW = 0,
	ENCODER_DIR_CCW
}Encoder_DirectionType;

/*==============================================================
 *                      Function Prototypes
 *============================================================== */

/*
 * Description : Configures the direction pin as input, initializes and
 *               enables the configured EXTI line, and registers the
 *               internal pulse-counting ISR with the MEXTI callback API.
 * NOTE        : Global interrupts (sei() / your GINT driver) must still
 *               be enabled by the application - that is outside the
 *               scope of the MEXTI/MDIO files provided for this driver.
 */
void HENCODER_voidInit(void);

/*
 * Description : Resets the pulse counter (and therefore net displacement)
 *               back to zero.
 */
void HENCODER_voidReset(void);

/*
 * Description : Returns the raw signed pulse count accumulated since the
 *               last reset. Positive = net Clockwise, Negative = net
 *               Counter-Clockwise.
 */
s32 HENCODER_s32GetPulseCount(void);

/*
 * Description : Returns the rotation direction recorded at the most
 *               recent pulse edge.
 */
Encoder_DirectionType HENCODER_enumGetDirection(void);

/*
 * Description : Computes shaft speed in RPM from the pulses counted since
 *               the previous call to this function, given the elapsed
 *               time (in ms) between the two calls.
 * Parameter   : A_u32ElapsedTimeMS - time elapsed since the previous call.
 *               Must be measured/supplied by the caller (e.g. via a Timer
 *               MCAL module), since no timer driver is used by this HAL.
 */
f32 HENCODER_f32GetRPM(u32 A_u32ElapsedTimeMS);

/*
 * Description : Computes linear speed in cm/s from the pulses counted
 *               since the previous call to this function, based on
 *               ENCODER_WHEEL_DIAMETER_CM.
 * Parameter   : A_u32ElapsedTimeMS - time elapsed since the previous call.
 */
f32 HENCODER_f32GetSpeedCmPerSec(u32 A_u32ElapsedTimeMS);

/*
 * Description : Returns total net displacement in centimeters, computed
 *               from the current signed pulse count (i.e. forward and
 *               reverse pulses cancel out - this is net displacement,
 *               not total path length traveled).
 */
u32 HENCODER_u32GetDistanceCM(void);

#endif /* HAL_ENCODER_ENCODER_INTERFACE_H_ */
