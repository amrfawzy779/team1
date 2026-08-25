/*
 * ADC_PROGRAM.c

 *
 *  Created on: Aug 24, 2026
 *      Author: Amr
 */

/*
 * ADC_PROGRAM.c
 *
 *  Created on: Aug 24, 2026
 *      Author: Amr
 */

#include "../INCLUDE/LIB/STD_TYPES.h"
#include "../INCLUDE/LIB/BIT_MATH.h"

#include "../include/mcal/ADC/ADC_CFG.h"
#include "../include/mcal/ADC/ADC_INTERFACE.h"
#include "../include/mcal/ADC/ADC_PRIVATE.h"

/************************************************************************************************/
/* Function Name : MADC_voidInit                                                                */
/* Description   : Initialization of ADC according to configuration in ADC_CFG.h                */
/* Fun. Return   : void                                                                         */
/************************************************************************************************/
void MADC_voidInit(void)
{
    /* 1. Select Voltage Reference */
    #if ADC_VREF_SELECTION == AREF_VREF
        CLR_BIT(ADMUX, REFS1);
        CLR_BIT(ADMUX, REFS0);
    #elif ADC_VREF_SELECTION == AVCC_VREF
        CLR_BIT(ADMUX, REFS1);
        SET_BIT(ADMUX, REFS0);
    #elif ADC_VREF_SELECTION == INTERNAL_2_56_VREF
        SET_BIT(ADMUX, REFS1);
        SET_BIT(ADMUX, REFS0);
    #endif

    /* 2. Select Right Adjust Result (for 10-bit resolution) */
    CLR_BIT(ADMUX, ADLAR);

    /* 3. Select Prescaler */
    /* Clear the first 3 bits (ADPS2, ADPS1, ADPS0) first */
    ADCSRA &= 0xF8; // 0b11111000

    #if ADC_PRESCALER_SELECTION == PRESCALER_DIV_2
        SET_BIT(ADCSRA, ADPS0);
    #elif ADC_PRESCALER_SELECTION == PRESCALER_DIV_4
        SET_BIT(ADCSRA, ADPS1);
    #elif ADC_PRESCALER_SELECTION == PRESCALER_DIV_8
        SET_BIT(ADCSRA, ADPS1);
        SET_BIT(ADCSRA, ADPS0);
    #elif ADC_PRESCALER_SELECTION == PRESCALER_DIV_16
        SET_BIT(ADCSRA, ADPS2);
    #elif ADC_PRESCALER_SELECTION == PRESCALER_DIV_32
        SET_BIT(ADCSRA, ADPS2);
        SET_BIT(ADCSRA, ADPS0);
    #elif ADC_PRESCALER_SELECTION == PRESCALER_DIV_64
        SET_BIT(ADCSRA, ADPS2);
        SET_BIT(ADCSRA, ADPS1);
    #elif ADC_PRESCALER_SELECTION == PRESCALER_DIV_128
        SET_BIT(ADCSRA, ADPS2);
        SET_BIT(ADCSRA, ADPS1);
        SET_BIT(ADCSRA, ADPS0);
    #endif

    /* 4. Enable ADC */
    SET_BIT(ADCSRA, ADEN);
}

/************************************************************************************************/
/* Function Name : MADC_voidGetDigitalValue                                                     */
/* Description   : Get Analog Reading From ADC (Synchronous / Polling mode)                     */
/* Fun. Argument : A_ADCChannel (from ADC_CHANNELS enum)                                        */
/* Fun. Return   : u16 (The 10-bit digital value)                                               */
/************************************************************************************************/
u16 MADC_voidGetDigitalValue(ADC_CHANNELS A_ADCChannel)
{
    /* 1. Select Channel (Clear first 5 bits MUX4:0 then set the desired channel) */
    ADMUX &= 0xE0;                   // 0b11100000 (Clear channel selection bits)
    ADMUX |= (A_ADCChannel & 0x1F);  // 0x1F = 0b00011111 (Ensure we only set MUX bits)

    /* 2. Start Conversion */
    SET_BIT(ADCSRA, ADSC);

    /* 3. Wait for conversion to complete (Polling ADIF Flag) */
    while (GET_BIT(ADCSRA, ADIF) == 0);

    /* 4. Clear ADIF flag (by writing 1 to it as per datasheet) */
    SET_BIT(ADCSRA, ADIF);

    /* 5. Return the 10-bit result directly from ADC_DATA_REG */
    return ADC_DATA_REG;
}

