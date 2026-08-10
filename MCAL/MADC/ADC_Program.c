/*
 * ADC_Program.c
 *
 *  Created on: Aug 10, 2024
 *      Author: DELL
 */

#include "../../LIB/STD_Types.h"
#include "../../LIB/BIT_Math.h"
#include "ADC_Register.h"
#include "ADC_Private.h"
#include "ADC_Interface.h"
#include "ADC_Config.h"

#ifndef NULL
#define NULL ((void *)0)
#endif

static void (* GP_AdcCallBack)(void) = NULL;

void MADC_voidInit(void)
{
	/* Setting division factor (Prescaler) */
	if (ADC_DivFactor == ADC_2)
	{
		clear_bit(ADC_ADCSRA, ADC_ADCSRA_ADPS0);
		clear_bit(ADC_ADCSRA, ADC_ADCSRA_ADPS1);
		clear_bit(ADC_ADCSRA, ADC_ADCSRA_ADPS2);
	}
	else if (ADC_DivFactor == ADC_4)
	{
		clear_bit(ADC_ADCSRA, ADC_ADCSRA_ADPS0);
		set_bit(ADC_ADCSRA, ADC_ADCSRA_ADPS1);
		clear_bit(ADC_ADCSRA, ADC_ADCSRA_ADPS2);
	}
	else if (ADC_DivFactor == ADC_8)
	{
		set_bit(ADC_ADCSRA, ADC_ADCSRA_ADPS0);
		set_bit(ADC_ADCSRA, ADC_ADCSRA_ADPS1);
		clear_bit(ADC_ADCSRA, ADC_ADCSRA_ADPS2);
	}
	else if (ADC_DivFactor == ADC_16)
	{
		clear_bit(ADC_ADCSRA, ADC_ADCSRA_ADPS0);
		clear_bit(ADC_ADCSRA, ADC_ADCSRA_ADPS1);
		set_bit(ADC_ADCSRA, ADC_ADCSRA_ADPS2);
	}
	else if (ADC_DivFactor == ADC_32)
	{
		set_bit(ADC_ADCSRA, ADC_ADCSRA_ADPS0);
		clear_bit(ADC_ADCSRA, ADC_ADCSRA_ADPS1);
		set_bit(ADC_ADCSRA, ADC_ADCSRA_ADPS2);
	}
	else if (ADC_DivFactor == ADC_64)
	{
		clear_bit(ADC_ADCSRA, ADC_ADCSRA_ADPS0);
		set_bit(ADC_ADCSRA, ADC_ADCSRA_ADPS1);
		set_bit(ADC_ADCSRA, ADC_ADCSRA_ADPS2);
	}
	else if (ADC_DivFactor == ADC_128)
	{
		set_bit(ADC_ADCSRA, ADC_ADCSRA_ADPS0);
		set_bit(ADC_ADCSRA, ADC_ADCSRA_ADPS1);
		set_bit(ADC_ADCSRA, ADC_ADCSRA_ADPS2);
	}

	/* Setting Reference Voltage */
	if (ADC_RefVoltage == ADC_AREF)
	{
		clear_bit(ADC_ADMUX, ADC_ADMUX_REFS0);
		clear_bit(ADC_ADMUX, ADC_ADMUX_REFS1);
	}
	else if (ADC_RefVoltage == ADC_AVCC)
	{
		set_bit(ADC_ADMUX, ADC_ADMUX_REFS0);
		clear_bit(ADC_ADMUX, ADC_ADMUX_REFS1);
	}
	else if (ADC_RefVoltage == ADC_IntVoltage)
	{
		set_bit(ADC_ADMUX, ADC_ADMUX_REFS0);
		set_bit(ADC_ADMUX, ADC_ADMUX_REFS1);
	}

	/* Setting Adjustment Mode */
	if (ADC_AdjMode == ADC_RIGHT_LEFT)
	{
		clear_bit(ADC_ADMUX, ADC_ADMUX_ADLAR);
	}
	else if (ADC_AdjMode == ADC_LEFT_RIGHT)
	{
		set_bit(ADC_ADMUX, ADC_ADMUX_ADLAR);
	}

	/* Setting Conversion Mode & Auto Trigger Source */
	if (ADC_ConvMode == ADC_Automatic)
	{
		set_bit(ADC_ADCSRA, ADC_ADCSRA_ADATE);

		if (ADC_TriggerMode == ADC_FreeRunning)
		{
			clear_bit(ADC_SFIOR, ADC_SFIOR_ADTS0);
			clear_bit(ADC_SFIOR, ADC_SFIOR_ADTS1);
			clear_bit(ADC_SFIOR, ADC_SFIOR_ADTS2);
		}
		else if (ADC_TriggerMode == ADC_AnalogComp)
		{
			set_bit(ADC_SFIOR, ADC_SFIOR_ADTS0);
			clear_bit(ADC_SFIOR, ADC_SFIOR_ADTS1);
			clear_bit(ADC_SFIOR, ADC_SFIOR_ADTS2);
		}
		else if (ADC_TriggerMode == ADC_EXTI0)
		{
			clear_bit(ADC_SFIOR, ADC_SFIOR_ADTS0);
			set_bit(ADC_SFIOR, ADC_SFIOR_ADTS1);
			clear_bit(ADC_SFIOR, ADC_SFIOR_ADTS2);
		}
		else if (ADC_TriggerMode == ADC_CompMatchA)
		{
			set_bit(ADC_SFIOR, ADC_SFIOR_ADTS0);
			set_bit(ADC_SFIOR, ADC_SFIOR_ADTS1);
			clear_bit(ADC_SFIOR, ADC_SFIOR_ADTS2);
		}
		else if (ADC_TriggerMode == ADC_Overflow0)
		{
			clear_bit(ADC_SFIOR, ADC_SFIOR_ADTS0);
			clear_bit(ADC_SFIOR, ADC_SFIOR_ADTS1);
			set_bit(ADC_SFIOR, ADC_SFIOR_ADTS2);
		}
		else if (ADC_TriggerMode == ADC_CompMatchB)
		{
			set_bit(ADC_SFIOR, ADC_SFIOR_ADTS0);
			clear_bit(ADC_SFIOR, ADC_SFIOR_ADTS1);
			set_bit(ADC_SFIOR, ADC_SFIOR_ADTS2);
		}
		else if (ADC_TriggerMode == ADC_Overflow1)
		{
			clear_bit(ADC_SFIOR, ADC_SFIOR_ADTS0);
			set_bit(ADC_SFIOR, ADC_SFIOR_ADTS1);
			set_bit(ADC_SFIOR, ADC_SFIOR_ADTS2);
		}
		else if (ADC_TriggerMode == ADC_CaptureEvent)
		{
			set_bit(ADC_SFIOR, ADC_SFIOR_ADTS0);
			set_bit(ADC_SFIOR, ADC_SFIOR_ADTS1);
			set_bit(ADC_SFIOR, ADC_SFIOR_ADTS2);
		}
	}
	else if (ADC_ConvMode == ADC_Manual)
	{
		clear_bit(ADC_ADCSRA, ADC_ADCSRA_ADATE);
	}

	/* Polling or Interrupt Selection */
	if (ADC_OuputMode == ADC_INTERRUPT)
	{
		set_bit(ADC_ADCSRA, ADC_ADCSRA_ADIE);
	}

	/* ADC Enable */
	set_bit(ADC_ADCSRA, ADC_ADCSRA_ADEN);
}

void MADC_voidStartConv(void)
{
	/* Clear channel selection bits (MUX0..4) while keeping config bits */
	ADC_ADMUX &= 0xE0;
	ADC_ADMUX |= (ADC_CHANNEL & 0x1F);

	/* Start Conversion */
	set_bit(ADC_ADCSRA, ADC_ADCSRA_ADSC);

	if (ADC_OuputMode == ADC_BOOLING)
	{
		while ((read_bit(ADC_ADCSRA, ADC_ADCSRA_ADIF)) == 0);
		set_bit(ADC_ADCSRA, ADC_ADCSRA_ADIF); /* Clear flag by writing 1 */
	}
}

u16 MADC_u16ReadOut(void)
{
	u16 L_u16Result = 0;

	if (ADC_AdjMode == ADC_RIGHT_LEFT)
	{
		/* Right adjustment: read 10-bit register directly */
		L_u16Result = ADC_ADCLH;
	}
	else if (ADC_AdjMode == ADC_LEFT_RIGHT)
	{
		/* Left adjustment: read ADCH shifted appropriately */
		L_u16Result = ((u16)ADC_ADCH << 2);
	}

	return L_u16Result;
}

void MADC_voidAdcCallBack(void (*PTR)(void))
{
	if (PTR != NULL)
	{
		GP_AdcCallBack = PTR;
	}
}

/* ADC Conversion Complete ISR */
void __vector_16(void) __attribute__((signal, used, externally_visible));
void __vector_16(void)
{
	if (GP_AdcCallBack != NULL)
	{
		GP_AdcCallBack();
	}
}
