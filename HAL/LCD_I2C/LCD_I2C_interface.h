/*
 * LCD_I2C_interface.h
 *
 *  HAL Driver for 16x2 / 20x4 LCD via PCF8574 I2C Backpack
 *  Layer  : HAL
 *  Built entirely on top of : MCAL/MI2C (T2C_int.h)
 */

#ifndef HAL_LCD_I2C_LCD_I2C_INTERFACE_H_
#define HAL_LCD_I2C_LCD_I2C_INTERFACE_H_

#include "../../LIB/STD_Types.h"

/*==============================================================
 *                    Configuration Options
 *============================================================== */
#define LCD_I2C_SLAVE_ADDRESS      0x27        /* PCF8574 7-bit address (0x27 or 0x3F common) */
#define LCD_I2C_SCL_FREQUENCY      100000UL    /* Bus speed, passed to MTWI_voidMasterInt */

#define LCD_NUM_ROWS                2          /* 2 for 16x2, 4 for 20x4 */
#define LCD_NUM_COLS                16         /* 16 for 16x2, 20 for 20x4 */

/*--------------------------------------------------------------
 * PCF8574 <-> LCD pin mapping (standard I2C backpack wiring)
 * P0 = RS   P1 = RW   P2 = E   P3 = Backlight   P4..P7 = D4..D7
 *------------------------------------------------------------*/
#define LCD_I2C_RS_BIT              0
#define LCD_I2C_RW_BIT              1
#define LCD_I2C_EN_BIT              2
#define LCD_I2C_BACKLIGHT_BIT       3

/*==============================================================
 *                      Function Prototypes
 *============================================================== */

/*
 * Description : Configures the TWI bit rate (via MTWI_voidMasterInt) and
 *               runs the HD44780 4-bit wake-up/init sequence over I2C.
 */
void LCD_voidInit(void);

/*
 * Description : Sends a raw instruction byte to the LCD's command register.
 */
void LCD_voidSendCommand(u8 A_u8Command);

/*
 * Description : Sends a single ASCII character to be displayed at the
 *               current cursor position.
 */
void LCD_voidSendChar(u8 A_u8Data);

/*
 * Description : Sends a null-terminated string starting at the current
 *               cursor position.
 */
void LCD_voidSendString(u8 *A_pu8String);

/*
 * Description : Moves the cursor to the given zero-based Row/Column.
 */
void LCD_voidSetCursor(u8 A_u8Row, u8 A_u8Col);

/*
 * Description : Clears the display and returns the cursor to (0,0).
 */
void LCD_voidClear(void);

#endif /* HAL_LCD_I2C_LCD_I2C_INTERFACE_H_ */
