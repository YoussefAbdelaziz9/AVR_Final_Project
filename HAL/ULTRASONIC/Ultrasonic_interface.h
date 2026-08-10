/*
 * Ultrasonic_interface.h
 *
 *  HAL Driver for HC-SR04 Ultrasonic Distance Sensor
 *  Layer  : HAL
 *  Built on top of : MCAL/MDIO (Trigger pin) and MCAL/MTIMER1 (Echo/ICU)
 */

#ifndef HAL_ULTRASONIC_ULTRASONIC_INTERFACE_H_
#define HAL_ULTRASONIC_ULTRASONIC_INTERFACE_H_

#include "../../LIB/STD_Types.h"

/*==============================================================
 *                      Pin Configuration
 *==============================================================
 * Trigger : any general purpose DIO pin (configurable below)
 * Echo    : MUST be wired to ICP1 (PD6 on ATmega32), since the
 *           measurement relies on Timer1's built-in Input Capture
 *           Unit (MTIMER1_u16TonCalc uses ICR1/ICES1 internally).
 *============================================================== */
#define ULTRASONIC_TRIG_PORT       DIO_PORTB
#define ULTRASONIC_TRIG_PIN        PINB0

#define ULTRASONIC_ECHO_PORT       DIO_PORTB
#define ULTRASONIC_ECHO_PIN        PINB6   /* ICP1 - fixed by hardware */

/*==============================================================
 *                      Function Prototypes
 *============================================================== */

/*
 * Description : Configures the Trigger pin as output (idle LOW), the
 *               Echo pin as input, and starts Timer1 so it is ready
 *               to be used by the ICU.
 * NOTE        : Call MTIMER1_voidICUIntEnable() from the APP layer
 *               separately if you also want the capture interrupt
 *               enabled; this driver uses the blocking
 *               MTIMER1_u16TonCalc() API for measurement.
 */
void HULTRASONIC_voidInit(void);

/*
 * Description : Sends the 10us Trigger pulse, measures the Echo pulse
 *               width using Timer1's ICU (via MTIMER1_u16TonCalc), and
 *               returns the calculated distance in centimeters.
 * Returns     : Distance in centimeters (0 - ~400 cm typical HC-SR04 range).
 */
u16 HULTRASONIC_u16GetDistanceCM(void);

#endif /* HAL_ULTRASONIC_ULTRASONIC_INTERFACE_H_ */
