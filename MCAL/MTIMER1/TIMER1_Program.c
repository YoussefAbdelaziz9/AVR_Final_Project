/*
 * TIMER1_Program.c
 *
 *  Created on: Aug 14, 2024
 *      Author: DELL
 */
#include "../../LIB/STD_Types.h"
#include "../../LIB/BIT_Math.h"
#include "TIMER1_Interface.h"
#include "TIMER1_Private.h"
#include "TIMER1_Register.h"
#include "TIMER1_Config.h"

/* Local NULL Definition */
#ifndef NULL
#define NULL ((void *)0)
#endif

void (* GP_OvCallback)(void)   = NULL;
void (* GP_CM1ACallback)(void) = NULL;
void (* GP_CM1BCallback)(void) = NULL;
void (* GP_CapCallBack)(void)   = NULL;

u32 G_u32Counter = 0;

void MTIMER1_voidTimer1Init(void)
{
	/* Select Timer1 Mode */
#if Timer1Mode == NormalMode
	clear_bit(TCCR1A, WGM10);
	clear_bit(TCCR1A, WGM11);
	clear_bit(TCCR1B, WGM12);
	clear_bit(TCCR1B, WGM13);
#elif Timer1Mode == PwmPhaseCorrect_8
	set_bit(TCCR1A, WGM10);
	clear_bit(TCCR1A, WGM11);
	clear_bit(TCCR1B, WGM12);
	clear_bit(TCCR1B, WGM13);
#elif Timer1Mode == PwmPhaseCorrect_9
	clear_bit(TCCR1A, WGM10);
	set_bit(TCCR1A, WGM11);
	clear_bit(TCCR1B, WGM12);
	clear_bit(TCCR1B, WGM13);
#elif Timer1Mode == PwmPhaseCorrect_10
	set_bit(TCCR1A, WGM10);
	set_bit(TCCR1A, WGM11);
	clear_bit(TCCR1B, WGM12);
	clear_bit(TCCR1B, WGM13);
#elif Timer1Mode == CTC_OCR1A
	clear_bit(TCCR1A, WGM10);
	clear_bit(TCCR1A, WGM11);
	set_bit(TCCR1B, WGM12);
	clear_bit(TCCR1B, WGM13);
#elif Timer1Mode == PwmFast_8
	set_bit(TCCR1A, WGM10);
	clear_bit(TCCR1A, WGM11);
	set_bit(TCCR1B, WGM12);
	clear_bit(TCCR1B, WGM13);
#elif Timer1Mode == PwmFast_9
	clear_bit(TCCR1A, WGM10);
	set_bit(TCCR1A, WGM11);
	set_bit(TCCR1B, WGM12);
	clear_bit(TCCR1B, WGM13);
#elif Timer1Mode == PwmFast_10
	set_bit(TCCR1A, WGM10);
	set_bit(TCCR1A, WGM11);
	set_bit(TCCR1B, WGM12);
	clear_bit(TCCR1B, WGM13);
#elif Timer1Mode == PwmPhaseAndFreqCorrect_ICR1
	clear_bit(TCCR1A, WGM10);
	clear_bit(TCCR1A, WGM11);
	clear_bit(TCCR1B, WGM12);
	set_bit(TCCR1B, WGM13);
#elif Timer1Mode == PwmPhaseAndFreqCorrect_OCR1A
	set_bit(TCCR1A, WGM10);
	clear_bit(TCCR1A, WGM11);
	clear_bit(TCCR1B, WGM12);
	set_bit(TCCR1B, WGM13);
#elif Timer1Mode == PwmPhaseCorrect_OCR1A
	set_bit(TCCR1A, WGM10);
	set_bit(TCCR1A, WGM11);
	clear_bit(TCCR1B, WGM12);
	set_bit(TCCR1B, WGM13);
#elif Timer1Mode == PwmPhaseCorrect_ICR1
	clear_bit(TCCR1A, WGM10);
	set_bit(TCCR1A, WGM11);
	clear_bit(TCCR1B, WGM12);
	set_bit(TCCR1B, WGM13);
#elif Timer1Mode == CTC_ICR1
	clear_bit(TCCR1A, WGM10);
	clear_bit(TCCR1A, WGM11);
	set_bit(TCCR1B, WGM12);
	set_bit(TCCR1B, WGM13);
#elif Timer1Mode == FastPwm_ICR1
	clear_bit(TCCR1A, WGM10);
	set_bit(TCCR1A, WGM11);
	set_bit(TCCR1B, WGM12);
	set_bit(TCCR1B, WGM13);
#elif Timer1Mode == FastPwm_OCR1A
	set_bit(TCCR1A, WGM10);
	set_bit(TCCR1A, WGM11);
	set_bit(TCCR1B, WGM12);
	set_bit(TCCR1B, WGM13);
#else
#error "Wrong Input For Timer1 Mode"
#endif

	/* Select Prescaler */
#if Timer1Prescaling == NoClkSource
	clear_bit(TCCR1B, CS10);
	clear_bit(TCCR1B, CS11);
	clear_bit(TCCR1B, CS12);
#elif Timer1Prescaling == NoPrescaling
	set_bit(TCCR1B, CS10);
	clear_bit(TCCR1B, CS11);
	clear_bit(TCCR1B, CS12);
#elif Timer1Prescaling == Prescaling_8
	clear_bit(TCCR1B, CS10);
	set_bit(TCCR1B, CS11);
	clear_bit(TCCR1B, CS12);
#elif Timer1Prescaling == Prescaling_64
	set_bit(TCCR1B, CS10);
	set_bit(TCCR1B, CS11);
	clear_bit(TCCR1B, CS12);
#elif Timer1Prescaling == Prescaling_256
	clear_bit(TCCR1B, CS10);
	clear_bit(TCCR1B, CS11);
	set_bit(TCCR1B, CS12);
#elif Timer1Prescaling == Prescaling_1024
	set_bit(TCCR1B, CS10);
	clear_bit(TCCR1B, CS11);
	set_bit(TCCR1B, CS12);
#elif Timer1Prescaling == ExternalClk_Falling_edge
	clear_bit(TCCR1B, CS10);
	set_bit(TCCR1B, CS11);
	set_bit(TCCR1B, CS12);
#elif Timer1Prescaling == ExternalClk_Rising_edge
	set_bit(TCCR1B, CS10);
	set_bit(TCCR1B, CS11);
	set_bit(TCCR1B, CS12);
#endif

	/* Select Compare Output Mode For OC1A */
#if OC1A_CompareMode == NormalPortOperation
	clear_bit(TCCR1A, COM1A0);
	clear_bit(TCCR1A, COM1A1);
#elif OC1A_CompareMode == ToggleOnCM
	set_bit(TCCR1A, COM1A0);
	clear_bit(TCCR1A, COM1A1);
#elif OC1A_CompareMode == ClearOnCM
	clear_bit(TCCR1A, COM1A0);
	set_bit(TCCR1A, COM1A1);
#elif OC1A_CompareMode == SetOnCM
	set_bit(TCCR1A, COM1A0);
	set_bit(TCCR1A, COM1A1);
#endif

	/* Select Compare Output Mode For OC1B */
#if OC1B_CompareMode == NormalPortOperation
	clear_bit(TCCR1A, COM1B0);
	clear_bit(TCCR1A, COM1B1);
#elif OC1B_CompareMode == ToggleOnCM
	set_bit(TCCR1A, COM1B0);
	clear_bit(TCCR1A, COM1B1);
#elif OC1B_CompareMode == ClearOnCM
	clear_bit(TCCR1A, COM1B0);
	set_bit(TCCR1A, COM1B1);
#elif OC1B_CompareMode == SetOnCM
	set_bit(TCCR1A, COM1B0);
	set_bit(TCCR1A, COM1B1);
#endif
}

void MTIMER1_voidSetPreload(u16 A_u16PreloadValue)
{
	TCNT1 = A_u16PreloadValue;
}

void MTIMER1_voidSetOCR1A(u16 A_u16OCR1AValue)
{
	OCR1A = A_u16OCR1AValue;
}

void MTIMER1_voidSetOCR1B(u16 A_u16OCR1BValue)
{
	OCR1B = A_u16OCR1BValue;
}

void MTIMER1_voidSetICR1(u16 A_u16ICR1Value)
{
	ICR1 = A_u16ICR1Value;
}

void MTIMER1_voidOvIntEnable(void)
{
	set_bit(TIMSK, TOIE1);
}

void MTIMER1_voidOCR1AIntEnable(void)
{
	set_bit(TIMSK, OCIE1A);
}

void MTIMER1_voidOCR1BIntEnable(void)
{
	set_bit(TIMSK, OCIE1B);
}

void MTIMER1_voidICUIntEnable(void)
{
	set_bit(TIMSK, TICIE1);
}

u16 MTIMER1_u16TonCalc(void)
{
	u16 L_u16FirstRising = 0, L_u16FirstFalling = 0, L_u16TonValue = 0;

	/* Detect Rising Edge */
	set_bit(TCCR1B, ICES1);
	set_bit(TCCR1B, ICNC1);
	set_bit(TIFR, ICF1);
	while ((read_bit(TIFR, ICF1)) == ICR1_NotCaptured);
	L_u16FirstRising = ICR1 + (u16)(ICR1_OVF * G_u32Counter);
	set_bit(TIFR, ICF1);

	/* Detect Falling Edge */
	clear_bit(TCCR1B, ICES1); /* Corrected from set_bit to clear_bit to detect falling edge */
	clear_bit(TCCR1B, ICNC1);
	while ((read_bit(TIFR, ICF1)) == ICR1_NotCaptured);
	L_u16FirstFalling = ICR1 + (u16)(ICR1_OVF * G_u32Counter);
	set_bit(TIFR, ICF1);

	G_u32Counter = ICR1_RestartCounting;
	L_u16TonValue = L_u16FirstFalling - L_u16FirstRising;
	L_u16TonValue = (u16)(L_u16TonValue * ((f32)Timer1Prescaling / F_Sys));

	return L_u16TonValue;
}

/* CallBack Functions Registration */

void MTIMER1_voidOvCallBack(void (*ptr)(void))
{
	if (ptr != NULL)
	{
		GP_OvCallback = ptr;
	}
}

void MTIMER1_voidOCR1ACallBack(void (*ptr)(void))
{
	if (ptr != NULL)
	{
		GP_CM1ACallback = ptr;
	}
}

void MTIMER1_voidOCR1BCallBack(void (*ptr)(void))
{
	if (ptr != NULL)
	{
		GP_CM1BCallback = ptr;
	}
}

void MTIMER1_voidOCapCallBack(void (*ptr)(void))
{
	if (ptr != NULL)
	{
		GP_CapCallBack = ptr;
	}
}

/* Interrupt Service Routines (ISRs) */

/* Timer1 Capture Event ISR */
void __vector_6(void) __attribute__((signal, used, externally_visible));
void __vector_6(void)
{
	if (GP_CapCallBack != NULL)
	{
		GP_CapCallBack();
	}
}

/* Timer1 Compare Match A ISR */
void __vector_7(void) __attribute__((signal, used, externally_visible));
void __vector_7(void)
{
	if (GP_CM1ACallback != NULL)
	{
		GP_CM1ACallback();
	}
}

/* Timer1 Compare Match B ISR */
void __vector_8(void) __attribute__((signal, used, externally_visible));
void __vector_8(void)
{
	if (GP_CM1BCallback != NULL)
	{
		GP_CM1BCallback();
	}
}

/* Timer1 Overflow ISR */
void __vector_9(void) __attribute__((signal, used, externally_visible));
void __vector_9(void)
{
	if (GP_OvCallback != NULL)
	{
		GP_OvCallback();
	}
}
