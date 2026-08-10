/*
 * LineFollower_interface.h
 *
 *  HAL Driver for IR Array Line Follower Module
 *  Layer  : HAL
 *  Built on top of : MCAL/MDIO (digital reading) and MCAL/MADC (analog reading)
 */

#ifndef HAL_LINEFOLLOWER_LINEFOLLOWER_INTERFACE_H_
#define HAL_LINEFOLLOWER_LINEFOLLOWER_INTERFACE_H_

#include "../../LIB/STD_Types.h"

/*==============================================================
 *                    Configuration Options
 *==============================================================
 * Select the reading technique for the module:
 *   LINEFOLLOWER_DIGITAL_MODE -> reads sensors as HIGH/LOW via MDIO
 *   LINEFOLLOWER_ANALOG_MODE  -> reads sensors as raw values via MADC
 *============================================================== */
#define LINEFOLLOWER_DIGITAL_MODE      0
#define LINEFOLLOWER_ANALOG_MODE       1

#define LINEFOLLOWER_MODE              LINEFOLLOWER_DIGITAL_MODE

/* Number of IR sensors on the array (odd numbers recommended: 3, 5, 7 ...) */
#define LINEFOLLOWER_NUM_SENSORS       5

/* Index (0-based) of the middle sensor, used as the Center reference */
#define LINEFOLLOWER_CENTER_INDEX      2

/*--------------------------------------------------------------
 * Digital Mode Pin Mapping (used only if LINEFOLLOWER_MODE ==
 * LINEFOLLOWER_DIGITAL_MODE). One {Port, Pin} pair per sensor,
 * ordered from left-most sensor to right-most sensor.
 *------------------------------------------------------------*/
#define LINEFOLLOWER_DIGITAL_PORTS   {DIO_PORTA, DIO_PORTA, DIO_PORTA, DIO_PORTA, DIO_PORTA}
#define LINEFOLLOWER_DIGITAL_PINS    {PINA0, PINA1, PINA2, PINA3, PINA4}

/* Logic level reported by the sensor's comparator when it detects
 * the line. Flip to LOW if your module's output is active-low. */
#define LINEFOLLOWER_LINE_DETECTED_LEVEL   HIGH

/*--------------------------------------------------------------
 * Analog Mode Configuration (used only if LINEFOLLOWER_MODE ==
 * LINEFOLLOWER_ANALOG_MODE)
 *
 * IMPORTANT LIMITATION: the attached MADC driver (MCAL/MADC) is
 * hard-wired to a single, compile-time channel selected via
 * ADC_CHANNEL in ADC_Config.h -- MADC_voidStartConv() takes no
 * channel argument, so it cannot scan multiple sensors on its own.
 * This driver reads whichever single channel is currently configured
 * in ADC_Config.h and compares it to the threshold below for every
 * "sensor" index. For true multi-sensor analog scanning, extend
 * MADC_voidStartConv()/ADC_Interface.h to accept a channel parameter.
 *------------------------------------------------------------*/
#define LINEFOLLOWER_ANALOG_THRESHOLD      512   /* 0 - 1023, 10-bit ADC */

/*==============================================================
 *                      Position Status
 *============================================================== */
typedef enum
{
	LINEFOLLOWER_ON_LEFT = 0,
	LINEFOLLOWER_ON_CENTER,
	LINEFOLLOWER_ON_RIGHT,
	LINEFOLLOWER_OUT_OF_TRACK
}LineFollower_PositionType;

/*==============================================================
 *                      Function Prototypes
 *============================================================== */

/*
 * Description : Initializes all sensors according to the selected
 *               LINEFOLLOWER_MODE (DIO pins as input, or the ADC module).
 */
void HLINEFOLLOWER_voidInit(void);

/*
 * Description : Reads a single sensor by its index
 *               (0 .. LINEFOLLOWER_NUM_SENSORS - 1).
 * Returns     : 1 if the sensor detects the line, 0 otherwise.
 */
u8 HLINEFOLLOWER_u8ReadSensor(u8 A_u8SensorIndex);

/*
 * Description : Reads all sensors and returns an aggregated position
 *               status (Left / Center / Right / Out of Track), based
 *               on a weighted average of the active sensor indices.
 */
LineFollower_PositionType HLINEFOLLOWER_enumGetPosition(void);

#endif /* HAL_LINEFOLLOWER_LINEFOLLOWER_INTERFACE_H_ */
