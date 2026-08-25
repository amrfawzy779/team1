/*
 * TIMERS_CFG.h
 *
 *  Created on: Aug 24, 2026
 *      Author: Amr
 */

#ifndef INCLUDE_MCAL_TIMERS_TIMERS_CFG_H_
#define INCLUDE_MCAL_TIMERS_TIMERS_CFG_H_

/* NORMAL_MODE 0
#define PHASE_CORRECT_MODE 1
#define CTC_MODE  2
#define FAST_PWM_MODE  3*/

/*

000 No clock source (Timer/Counter stopped).
0 0 1 clkI/O/(No prescaling)
0 1 0 clkI/O/8 (From prescaler
0 1 1 clkI/O/64 (From prescaler)
1 0 0 clkI/O/256 (From prescaler)
1 0 1 clkI/O/1024 (From prescaler)
1 1 0 External clock source on T0 pin. Clock on falling edge.
1 1 1 External clock source on T0 pin. Clock on rising edge.

*/


/*0 0 Normal port operation, .
0 1 Toggle OC0 on compare match
1 0 Clear OC0 on compare match
1 1 Set OC0 on compare matc*/

/*NORMAL_DIO_PIN 0
 TOGGLE_CTC  1
 CLR_CTC   2
 SET_CTC*/

#define TIMER0_MODE NORMAL_MODE



#define TIMER0_CLK_CFG 0b010

#define TIMER0_CTC_OC0_PIN_MODE NORMAL_DIO_PIN



/*0 0 Normal port operation, OC0 disconnected.
0 1 Reserved
1 0 Clear OC0 on compare match, set OC0 at TOP
1 1 Set OC0 on compare match, clear OC0 at TOP*/







#define TIMER0_FAST_PWM_PIN_MODE  CLEAR_PWM




#endif /* INCLUDE_MCAL_TIMERS_TIMERS_CFG_H_ */
