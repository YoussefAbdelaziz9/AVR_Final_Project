/*
 * Ultrasonic_Poll.h
 *
 * Ultra-fast software polling driver for HC-SR04 on ATmega32 @ 8MHz.
 * PB0 = TRIG, PB1 = ECHO
 */

#ifndef ULTRASONIC_POLL_H_
#define ULTRASONIC_POLL_H_

#ifndef F_CPU
#define F_CPU 8000000UL
#endif
#include <util/delay.h>

#include "../LIB/STD_Types.h"
#include "../MCAL/MDIO/DIO_Interface.h"

/* ================= Pin Mapping ================= */
#define US_TRIG_PORT    DIO_PORTB
#define US_TRIG_PIN     PINB0
#define US_ECHO_PORT    DIO_PORTB
#define US_ECHO_PIN     PINB1

/* ================= Tunables ===================== */
#define OBSTACLE_DISTANCE_CM   10u     /* Stop threshold set to 10 cm */
#define US_NO_OBSTACLE_CM       999u   /* Sentinel value for open space */

static inline void US_voidInit(void)
{
    MDIO_void_SetDir(US_TRIG_PORT, US_TRIG_PIN, PIN_OUTPUT);
    MDIO_void_PinWrite(US_TRIG_PORT, US_TRIG_PIN, LOW);
    MDIO_void_SetDir(US_ECHO_PORT, US_ECHO_PIN, PIN_INPUT);
}

static inline u16 US_u16GetDistanceCM(void)
{
    u16 wait_ticks = 0;
    u16 echo_ticks = 0;

    /* 10us Trigger Pulse */
    MDIO_void_PinWrite(US_TRIG_PORT, US_TRIG_PIN, HIGH);
    _delay_us(10);
    MDIO_void_PinWrite(US_TRIG_PORT, US_TRIG_PIN, LOW);

    /* Fast wait for Echo HIGH (Timeout ~500us to eliminate lag) */
    while (MDIO_u8_PinRead(US_ECHO_PORT, US_ECHO_PIN) == LOW)
    {
        wait_ticks++;
        if (wait_ticks > 120u)
        {
            return US_NO_OBSTACLE_CM; /* No obstacle in sight */
        }
    }

    /* Measure Echo duration (Capped at ~30 cm max) */
    while (MDIO_u8_PinRead(US_ECHO_PORT, US_ECHO_PIN) == HIGH)
    {
        echo_ticks++;
        if (echo_ticks > 1000u)
        {
            return US_NO_OBSTACLE_CM; /* Object too far */
        }
    }

    /* Convert tick count to centimeters for ATmega32 @ 8MHz */
    u16 distance = (u16)(echo_ticks / 16u);

    return (distance == 0) ? US_NO_OBSTACLE_CM : distance;
}

#endif /* ULTRASONIC_POLL_H_ */
