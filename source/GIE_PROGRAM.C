/*
 * GIE_PROGRAM.C
 *
 *  Created on: Aug 24, 2026
 *      Author: Amr
 */

#ifndef SOURCE_GIE_PROGRAM_C_
#define SOURCE_GIE_PROGRAM_C_
#include "../include/LIB/BIT_MATH.h"
#include "../include/LIB/STD_TYPES.h"

// --- MCAL Directives ---



#include "../include/mcal/GIE/GIE_CFG.h"
#include "../include/mcal/GIE/GIE_INTERFACE.h"
#include "../include/mcal/GIE/GIE_PRIVATE.h"






void GIE_voidEnable(void)
{
    SET_BIT(SREG_REG, SREG_I);
}

void GIE_voidDisable(void)
{
    CLR_BIT(SREG_REG, SREG_I);
}


#endif
