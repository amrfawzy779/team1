#include <stdio.h>
#include <util/delay.h>
#include "../include/LIB/BIT_MATH.h"
#include "../include/LIB/STD_TYPES.h"
#include "../include/mcal/DIO/DIO_INTERFACE.h"
#include "../include/hal/KEYPAD/KEYPAD_INTERFACE.h"
#include "../include/hal/LCD/LCD_INTERFACE.h"
#include "../include/mcal/TIMERS/TIMERS_INTERFACE.h"

void App_Timer0_OVF_Action(void) {
    static u8 counter=0;
    counter++;
    if(counter == 2560){
        MTIMR0_voidSetPreloadvAlue(192);
        counter=0;
    }
}

void App_Timer0_CTC_Action(void) {
    static u8 counter=0;
    counter++;
    if(counter == 10000){
        counter=0;
    }
}

int main(void)
{
    u8  L_u8Key;
    u8  L_u8Operator       = 0;
    u8  L_u8State          = 0;
    u8  L_u8DivByZero      = 0;
    s32 L_s32FirstOperand  = 0;
    s32 L_s32SecondOperand = 0;
    s32 L_s32Result        = 0;

    MDIO_voidInit();
    KEYPAD_voidInit();
    HLCD_voidInit();

    MTIMER0_voidInit();
    MTIMR0_voidSetPreloadvAlue(192);
    MTIMER0_voidSetOVFCallback(App_Timer0_OVF_Action);

    __asm__ volatile ("sei" ::: "memory");

    HLCD_voidGoToPos(LCDROW1, col1);
    HLCD_voidSendString((u8 *)"Calculator Ready");
    _delay_ms(700);
    HLCD_voidClearDisplay();

    while (1)
    {
        L_u8Key = KEYPAD_u8GetPressedKey();

        if (L_u8Key != KEY_NOT_PRESSED)
        {
            if ((L_u8Key >= '0') && (L_u8Key <= '9'))
            {
                if (L_u8State == 2)
                {
                    HLCD_voidClearDisplay();
                    L_s32FirstOperand  = 0;
                    L_s32SecondOperand = 0;
                    L_u8Operator       = 0;
                    L_u8State          = 0;
                }

                if (L_u8State == 0)
                {
                    if (L_s32FirstOperand < 100000000)
                    {
                        L_s32FirstOperand = (L_s32FirstOperand * 10) + (L_u8Key - '0');
                        HLCD_voidSendData(L_u8Key);
                    }
                }
                else
                {
                    if (L_s32SecondOperand < 100000000)
                    {
                        L_s32SecondOperand = (L_s32SecondOperand * 10) + (L_u8Key - '0');
                        HLCD_voidSendData(L_u8Key);
                    }
                }
            }
            else if ((L_u8Key == '+') || (L_u8Key == '-') ||
                     (L_u8Key == '*') || (L_u8Key == '/'))
            {
                if (L_u8State == 0)
                {
                    L_u8Operator       = L_u8Key;
                    L_s32SecondOperand = 0;
                    L_u8State          = 1;
                    HLCD_voidSendData(L_u8Key);
                }
                else if (L_u8State == 1)
                {
                    L_u8Operator = L_u8Key;
                }
                else if (L_u8State == 2)
                {
                    HLCD_voidClearDisplay();
                    L_s32FirstOperand  = L_s32Result;
                    LCD_voidWrite_s32Number(L_s32FirstOperand);
                    L_u8Operator       = L_u8Key;
                    L_s32SecondOperand = 0;
                    L_u8State          = 1;
                    HLCD_voidSendData(L_u8Key);
                }
            }
            else if (L_u8Key == '=')
            {
                if ((L_u8Operator != 0) && (L_u8State == 1))
                {
                    L_u8DivByZero = 0;

                    switch (L_u8Operator)
                    {
                        case '+': L_s32Result = L_s32FirstOperand + L_s32SecondOperand; break;
                        case '-': L_s32Result = L_s32FirstOperand - L_s32SecondOperand; break;
                        case '*': L_s32Result = L_s32FirstOperand * L_s32SecondOperand; break;
                        case '/':
                            if (L_s32SecondOperand == 0) { L_u8DivByZero = 1; }
                            else { L_s32Result = L_s32FirstOperand / L_s32SecondOperand; }
                            break;
                        default: break;
                    }

                    HLCD_voidSendData('=');
                    if (L_u8DivByZero == 1)
                    {
                        HLCD_voidSendString((u8 *)"Error");
                    }
                    else
                    {
                        LCD_voidWrite_s32Number(L_s32Result);
                    }
                    L_u8State = 2;
                }
            }
            else if (L_u8Key == 'C')
            {
                L_s32FirstOperand  = 0;
                L_s32SecondOperand = 0;
                L_u8Operator       = 0;
                L_u8State          = 0;
                HLCD_voidClearDisplay();
            }
        }
    }

    return 0;
}
