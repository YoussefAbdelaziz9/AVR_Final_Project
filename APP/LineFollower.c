#include "../LIB/STD_Types.h"
#include "../LIB/BIT_Math.h"

#include "../MCAL/MDIO/DIO_Interface.h"
#include "../MCAL/MTIMER1/TIMER1_Interface.h"

#include "LineFollower.h"

/* ================= BFD-1000 Configuration ===================== */
#define BFD1000_LINE_STATE   0

/* ================= Sensor Pin Mapping ===================== */
#define S0_PORT    DIO_PORTA
#define S0_PIN     PINA4
#define S1_PORT    DIO_PORTA
#define S1_PIN     PINA1
#define S2_PORT    DIO_PORTA
#define S2_PIN     PINA2
#define S3_PORT    DIO_PORTA
#define S3_PIN     PINA3
#define S4_PORT    DIO_PORTA
#define S4_PIN     PINA0

/* ================= Motor Direction Pin Mapping ============= */
#define IN1_PORT   DIO_PORTD
#define IN1_PIN    PIND5
#define IN2_PORT   DIO_PORTD
#define IN2_PIN    PIND2
#define IN3_PORT   DIO_PORTD
#define IN3_PIN    PIND4
#define IN4_PORT   DIO_PORTD
#define IN4_PIN    PIND3

/* ================= Speed Constants (0-255, 8-bit PWM) ====== */
#define MAX_SPEED            180u
#define SUPER_MEDIUM_SPEED   160u
#define MEDIUM_SPEED         130u
#define SUB_MEDIUM_SPEED     100u
#define SPIN_SPEED           140u

/* ================= Globals =================================== */
static u8 sensor_values[5];

/* ================= Private Prototypes ======================== */
static void Get_Sensor_Values(void);
static f32  Position(void);
static void Forward(u8 speedA, u8 speedB);
static void Spin_Right(u8 speed);
static void Spin_Left(u8 speed);
static void Speed(void);

/* Hardware Initialization */
void LineFollower_voidInit(void)
{
    /* Configure Sensors as Input */
    MDIO_void_SetDir(S0_PORT, S0_PIN, PIN_INPUT);
    MDIO_void_SetDir(S1_PORT, S1_PIN, PIN_INPUT);
    MDIO_void_SetDir(S2_PORT, S2_PIN, PIN_INPUT);
    MDIO_void_SetDir(S3_PORT, S3_PIN, PIN_INPUT);
    MDIO_void_SetDir(S4_PORT, S4_PIN, PIN_INPUT);

    /* Configure Motor Direction Pins as Output */
    MDIO_void_SetDir(IN1_PORT, IN1_PIN, PIN_OUTPUT);
    MDIO_void_SetDir(IN2_PORT, IN2_PIN, PIN_OUTPUT);
    MDIO_void_SetDir(IN3_PORT, IN3_PIN, PIN_OUTPUT);
    MDIO_void_SetDir(IN4_PORT, IN4_PIN, PIN_OUTPUT);

    /* Configure Timer1 PWM Pins (OC1A/OC1B) as Output */
    MDIO_void_SetDir(DIO_PORTD, PIND5, PIN_OUTPUT); /* ENA - OC1A */
    MDIO_void_SetDir(DIO_PORTD, PIND4, PIN_OUTPUT); /* ENB - OC1B */

    /* Initialize Timer1 and reset PWM output channels */
    MTIMER1_voidTimer1Init();
    MTIMER1_voidSetOCR1A(0);
    MTIMER1_voidSetOCR1B(0);
}

void LineFollower_voidRun(void)
{
    Get_Sensor_Values();

    /* Hard-edge recovery checks executed prior to smooth positional tracking */
    if (sensor_values[0] == 1 && sensor_values[1] == 0 && sensor_values[2] == 0 && sensor_values[3] == 0 && sensor_values[4] == 0)
    {
        Spin_Right(SPIN_SPEED);
    }
    else if (sensor_values[0] == 0 && sensor_values[1] == 0 && sensor_values[2] == 0 && sensor_values[3] == 0 && sensor_values[4] == 1)
    {
        Spin_Left(SPIN_SPEED);
    }
    else
    {
        Speed();
    }
}

static void Get_Sensor_Values(void)
{
    u8 raw_s0 = MDIO_u8_PinRead(S0_PORT, S0_PIN);
    u8 raw_s1 = MDIO_u8_PinRead(S1_PORT, S1_PIN);
    u8 raw_s2 = MDIO_u8_PinRead(S2_PORT, S2_PIN);
    u8 raw_s3 = MDIO_u8_PinRead(S3_PORT, S3_PIN);
    u8 raw_s4 = MDIO_u8_PinRead(S4_PORT, S4_PIN);

#if (BFD1000_LINE_STATE == 0)
    /* Invert readings so 1 always means "active on black line" */
    sensor_values[0] = !raw_s0;
    sensor_values[1] = !raw_s1;
    sensor_values[2] = !raw_s2;
    sensor_values[3] = !raw_s3;
    sensor_values[4] = !raw_s4;
#else
    sensor_values[0] = raw_s0;
    sensor_values[1] = raw_s1;
    sensor_values[2] = raw_s2;
    sensor_values[3] = raw_s3;
    sensor_values[4] = raw_s4;
#endif
}

static f32 Position(void)
{
    Get_Sensor_Values();

    if      (sensor_values[0]==0 && sensor_values[1]==0 && sensor_values[2]==1 && sensor_values[3]==0 && sensor_values[4]==0) return  0.0;
    else if (sensor_values[0]==0 && sensor_values[1]==1 && sensor_values[2]==1 && sensor_values[3]==0 && sensor_values[4]==0) return  0.5;
    else if (sensor_values[0]==0 && sensor_values[1]==1 && sensor_values[2]==0 && sensor_values[3]==0 && sensor_values[4]==0) return  1.0;
    else if (sensor_values[0]==1 && sensor_values[1]==1 && sensor_values[2]==0 && sensor_values[3]==0 && sensor_values[4]==0) return  1.5;
    else if (sensor_values[0]==1 && sensor_values[1]==0 && sensor_values[2]==0 && sensor_values[3]==0 && sensor_values[4]==0) return  2.0;
    else if (sensor_values[0]==0 && sensor_values[1]==0 && sensor_values[2]==1 && sensor_values[3]==1 && sensor_values[4]==0) return -0.5;
    else if (sensor_values[0]==0 && sensor_values[1]==0 && sensor_values[2]==0 && sensor_values[3]==1 && sensor_values[4]==0) return -1.0;
    else if (sensor_values[0]==0 && sensor_values[1]==0 && sensor_values[2]==0 && sensor_values[3]==1 && sensor_values[4]==1) return -1.5;
    else if (sensor_values[0]==0 && sensor_values[1]==0 && sensor_values[2]==0 && sensor_values[3]==0 && sensor_values[4]==1) return -2.0;

    /* Line lost / default case */
    return -3.0;
}

static void Forward(u8 speedA, u8 speedB)
{
    /* Right Motor Forward */
    MDIO_void_PinWrite(IN1_PORT, IN1_PIN, HIGH);
    MDIO_void_PinWrite(IN2_PORT, IN2_PIN, LOW);
    /* Left Motor Forward */
    MDIO_void_PinWrite(IN3_PORT, IN3_PIN, HIGH);
    MDIO_void_PinWrite(IN4_PORT, IN4_PIN, LOW);

    MTIMER1_voidSetOCR1A(speedA); /* ENA */
    MTIMER1_voidSetOCR1B(speedB); /* ENB */
}

static void Spin_Right(u8 speed)
{
    /* Right Motor Reverse, Left Motor Forward */
    MDIO_void_PinWrite(IN1_PORT, IN1_PIN, LOW);
    MDIO_void_PinWrite(IN2_PORT, IN2_PIN, HIGH);
    MDIO_void_PinWrite(IN3_PORT, IN3_PIN, HIGH);
    MDIO_void_PinWrite(IN4_PORT, IN4_PIN, LOW);

    MTIMER1_voidSetOCR1A(speed); /* ENA */
    MTIMER1_voidSetOCR1B(speed); /* ENB */
}

static void Spin_Left(u8 speed)
{
    /* Right Motor Forward, Left Motor Reverse */
    MDIO_void_PinWrite(IN1_PORT, IN1_PIN, HIGH);
    MDIO_void_PinWrite(IN2_PORT, IN2_PIN, LOW);
    MDIO_void_PinWrite(IN3_PORT, IN3_PIN, LOW);
    MDIO_void_PinWrite(IN4_PORT, IN4_PIN, HIGH);

    MTIMER1_voidSetOCR1A(speed); /* ENA */
    MTIMER1_voidSetOCR1B(speed); /* ENB */
}

static void Speed(void)
{
    f32 pos = Position();

    if      (pos ==  0.0) Forward(MAX_SPEED, MAX_SPEED);
    else if (pos == -0.5) Forward(SUPER_MEDIUM_SPEED, MAX_SPEED);
    else if (pos ==  0.5) Forward(MAX_SPEED, SUPER_MEDIUM_SPEED);
    else if (pos == -1.0) Forward(MEDIUM_SPEED, MAX_SPEED);
    else if (pos ==  1.0) Forward(MAX_SPEED, MEDIUM_SPEED);
    else if (pos == -1.5) Forward(SUB_MEDIUM_SPEED, MAX_SPEED);
    else if (pos ==  1.5) Forward(MAX_SPEED, SUB_MEDIUM_SPEED);
    else if (pos == -2.0) Spin_Right(SPIN_SPEED);
    else if (pos ==  2.0) Spin_Left(SPIN_SPEED);
}
