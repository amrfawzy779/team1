// --- Library Directives ---
#include <util/delay.h>
#include "../include/LIB/BIT_MATH.h"
#include "../include/LIB/STD_TYPES.h"

// --- MCAL Directives ---
#include "../include/mcal/DIO/DIO_INTERFACE.h"
#include "../include/mcal/EXTI/EXTI_INTERFACE.h"
#include "../include/mcal/EXTI/EXTI_PRIVATE.h"
#include "../include/mcal/EXTI/EXTI_CFG.h"

// --- Global Pointers to Functions ---
void (*EXTI0_Callback)(void) = NULL;
void (*EXTI1_Callback)(void) = NULL;
void (*EXTI2_Callback)(void) = NULL;

// --- EXTI Configuration Function ---
void MEXTI_voidConfig(EXTI_ID A_EXTI_ID, EXTI_SENSE_MODE A_EXTI_SENSE_MODE)
{
    if((A_EXTI_ID <= EXTI2) && (A_EXTI_SENSE_MODE <= RISING_EDGE))
    {
        switch(A_EXTI_ID)
        {
            case EXTI0:
                MCUCR &= ~(SENSE_MODE_MASK << EXTI0_SENSE_MODE_BITS);
                MCUCR |= (A_EXTI_SENSE_MODE << EXTI0_SENSE_MODE_BITS);
                break;
            case EXTI1:
                MCUCR &= ~(SENSE_MODE_MASK << EXTI1_SENSE_MODE_BITS);
                MCUCR |= (A_EXTI_SENSE_MODE << EXTI1_SENSE_MODE_BITS);
                break;
            case EXTI2:
                switch(A_EXTI_SENSE_MODE)
                {
                    case FALLING_EDGE: CLR_BIT(MCUCSR, EXTI2_SENSE_MODE_BITS); break;
                    case RISING_EDGE:  SET_BIT(MCUCSR, EXTI2_SENSE_MODE_BITS); break;
                    default:break;
                }

                break;
        }
    }
}

// --- EXTI Enable Function ---
void MEXTI_voidEnable(EXTI_ID A_EXTI_ID)
{
    if(A_EXTI_ID <= EXTI2)
    {
        switch(A_EXTI_ID)
        {
            /* Corrected: Using actual GICR bit numbers */
            case EXTI0: SET_BIT(GICR, 6); break;
            case EXTI1: SET_BIT(GICR, 7); break;
            case EXTI2: SET_BIT(GICR, 5); break;
        }
    }
}

// --- EXTI Disable Function ---
void MEXTI_voidDisable(EXTI_ID A_EXTI_ID)
{
    if(A_EXTI_ID <= EXTI2)
    {
        switch(A_EXTI_ID)
        {
            case EXTI0: CLR_BIT(GICR, 6); break;
            case EXTI1: CLR_BIT(GICR, 7); break;
            case EXTI2: CLR_BIT(GICR, 5); break;
        }
    }
}

// --- EXTI Clear Flag Function ---
void MEXTI_voidClearFlag(EXTI_ID A_EXTI_ID)
{
    if(A_EXTI_ID <= EXTI2)
    {
        switch(A_EXTI_ID)
        {
            /* Clear the flag by setting the flag bit to 1 in GIFR */
            case EXTI0: SET_BIT(GIFR, 6); break;
            case EXTI1: SET_BIT(GIFR, 7); break;
            case EXTI2: SET_BIT(GIFR, 5); break;
        }
    }
}

// --- EXTI Set Callback Function ---
void MEXTI_voidSetCallBack(EXTI_ID A_EXTI_ID, void(*ptrToFunc)(void))
{
    if((A_EXTI_ID <= EXTI2) && (ptrToFunc != NULL))
    {
        switch(A_EXTI_ID)
        {
            case EXTI0: EXTI0_Callback = ptrToFunc; break;
            case EXTI1: EXTI1_Callback = ptrToFunc; break;
            case EXTI2: EXTI2_Callback = ptrToFunc; break;
        }
    }
}

// ================= ISR Definitions =================

/* ISR for INT0 */
void __vector_1(void) __attribute__((signal));
void __vector_1(void)
{
    if(EXTI0_Callback != NULL)
    {
        EXTI0_Callback();
    }
}

/* ISR for INT1 */
void __vector_2(void) __attribute__((signal));
void __vector_2(void)
{
    if(EXTI1_Callback != NULL)
    {
        EXTI1_Callback();
    }
}

/* ISR for INT2 */
void __vector_3(void) __attribute__((signal));
void __vector_3(void)
{
    if(EXTI2_Callback != NULL)
    {
        EXTI2_Callback();
    }
}
