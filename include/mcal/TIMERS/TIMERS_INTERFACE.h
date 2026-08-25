/*
 * TIMERS_INTERFACE.h
 *
 *  Created on: Aug 24, 2026
 *      Author: Amr
 */

#ifndef INCLUDE_MCAL_TIMERS_TIMERS_INTERFACE_H_
#define INCLUDE_MCAL_TIMERS_TIMERS_INTERFACE_H_
//modes
#define NORMAL_MODE 0
#define PHASE_CORRECT_MODE 1
#define CTC_MODE  2
#define FAST_PWM_MODE  3

#define NORMAL_DIO_PIN 0
#define TOGGLE_CTC  1
#define CLR_CTC   2

#define SET_CTC   3

#define CLEAR_PWM  2
#define SET_PWM  3

void MTIMERO_voidInit();
void MTIMR0_voidSetPreloadvAlue(u8 A_u8NoOfTicks);
void MTIMR0_voidStopTimer();
void MTIMER0_voidSetOVFCallback(void(*A_PtrToFunc)(void));
void MTIMR0_voidSetOCR0Value(u8 A_u8OCR0Value);
void MTIMR0_voidSetCompareMatchCallback(void(*A_PtrToFunc)(void));

void  MTIMER0_voidSetFastPWMDutyCycle(u8 A_u8DutyCycle);




#endif /* INCLUDE_MCAL_TIMERS_TIMERS_INTERFACE_H_ */
