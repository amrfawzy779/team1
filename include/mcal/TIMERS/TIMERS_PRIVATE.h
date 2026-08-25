/*
 * TIMERS_PRIVATE.h
 *
 *  Created on: Aug 24, 2026
 *      Author: Amr
 */

#ifndef INCLUDE_MCAL_TIMERS_TIMERS_PRIVATE_H_
#define INCLUDE_MCAL_TIMERS_TIMERS_PRIVATE_H_

#define TCCR0    *((volatile u8*)0x53)
#define TCNT0    *((volatile u8*)0x52)
#define OCR0    *((volatile u8*)0x5C)
#define TIMSK    *((volatile u8*)0x59)
#define TIFR   *((volatile u8*)0x58)


#endif /* INCLUDE_MCAL_TIMERS_TIMERS_PRIVATE_H_ */
