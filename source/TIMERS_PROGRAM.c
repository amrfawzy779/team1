#include "../include/LIB/BIT_MATH.h"
#include "../include/LIB/STD_TYPES.h"
#include "../include/mcal/TIMERS/TIMERS_CFG.h"
#include "../include/mcal/TIMERS/TIMERS_INTERFACE.h"
#include "../include/mcal/TIMERS/TIMERS_PRIVATE.h"

void (*TIMER0_CTC_CALLBACK)(void) = NULL;
void (*TIMER0_OVF_CALLBACK)(void) = NULL;

void MTIMER0_voidInit(){
#if TIMER0_MODE == NORMAL_MODE
    CLR_BIT(TCCR0,3);
    CLR_BIT(TCCR0,6);
    SET_BIT(TIMSK,0);
    CLR_BIT(TIMSK,1);
    TCCR0 &= 0b11111000;
    TCCR0 |= TIMER0_CLK_CFG;

#elif TIMER0_MODE == PHASE_CORRECT_MODE

#elif TIMER0_MODE == CTC_MODE
    SET_BIT(TCCR0,3);
    CLR_BIT(TCCR0,6);
    SET_BIT(TIMSK,1);
    CLR_BIT(TIMSK,0);
    TCCR0 &= 0b11001000;
    TCCR0 |= (TIMER0_CLK_CFG | (TIMER0_CTC_OC0_PIN_MODE<<4));

#elif TIMER0_MODE == FAST_PWM_MODE
    SET_BIT(TCCR0,3);
    SET_BIT(TCCR0,6);

    CLR_BIT(TIMSK,1);
       CLR_BIT(TIMSK,0);

    TCCR0 &= 0b11001000;
    TCCR0 |= (TIMER0_CLK_CFG | (TIMER0_CTC_OC0_PIN_MODE<<4));






#endif
}

void MTIMR0_voidSetPreloadvAlue(u8 A_u8NoOfTicks){
    TCNT0 = A_u8NoOfTicks;
}

void MTIMR0_voidStopTimer(){
    TCCR0 &= 0b11111000;
}

void MTIMER0_voidSetOVFCallback(void(*A_PtrToFunc)(void)){
    if(A_PtrToFunc != NULL){
        TIMER0_OVF_CALLBACK = A_PtrToFunc;
    }
}

void MTIMR0_voidSetOCR0Value(u8 A_u8OCR0Value){
    OCR0 = A_u8OCR0Value;
}

void MTIMR0_voidSetCompareMatchCallback(void(*A_PtrToFunc)(void)){
    if(A_PtrToFunc != NULL){
        TIMER0_CTC_CALLBACK = A_PtrToFunc;
    }
}

void __vector_11(void) __attribute__((signal));
void __vector_11(void) {
    if(TIMER0_OVF_CALLBACK != NULL) {
        TIMER0_OVF_CALLBACK();
    }
}

void __vector_10(void) __attribute__((signal));
void __vector_10(void) {
    if(TIMER0_CTC_CALLBACK != NULL) {
        TIMER0_CTC_CALLBACK();
    }
}

void MTIMER0_voidSetFastPWMDutyCycle(u8 A_u8DutyCycle){
	if(A_u8DutyCycle <=100){
switch(TIMER0_FAST_PWM_PIN_MODE){
case CLEAR_PWM: OCR0 = ((u16)A_u8DutyCycle * 255) / 100;break;
case SET_PWM: OCR0 = 255 - (((u16)A_u8DutyCycle * 255) / 100);break;
default:break;
}



	}
}

