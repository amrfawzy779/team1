#include <stdio.h>
#include <util/delay.h>

#include "../include/LIB/BIT_MATH.h"
#include "../include/LIB/STD_TYPES.h"

#include "../include/hal/KEYPAD/KEYPAD_CFG.h"
#include "../include/hal/KEYPAD/KEYPAD_PRIVATE.h"
#include "../include/hal/KEYPAD/KEYPAD_INTERFACE.h"

#include "../include/mcal/DIO/DIO_INTERFACE.h"


u8 Global_u8ArrOfKeyValues[ROW_NO][COL_NO] = KEYPAD_KEYS;

static u8 G_u8ArrOfRows[ROW_NO] = KEYPAD_ROWS;
static u8 G_u8ArrOfCols[COL_NO] = KEYPAD_COLS;

void KEYPAD_voidInit(void)
{
    u8 L_u8Counter;

    /* Rows (PB0-PB3): outputs, idle HIGH */
    for (L_u8Counter = 0; L_u8Counter < ROW_NO; L_u8Counter++)
    {
    	MDIO_voidSetPINDirection(KEYPAD_PORT, G_u8ArrOfRows[L_u8Counter], DIO_OUTPUT);
    	MDIO_voidSetPinValue(KEYPAD_PORT, G_u8ArrOfRows[L_u8Counter], DIO_HIGH);
    }

    /* Cols (PB4-PB7): inputs with internal pull-up */
    for (L_u8Counter = 0; L_u8Counter < COL_NO; L_u8Counter++)
    {
    	MDIO_voidSetPINDirection(KEYPAD_PORT, G_u8ArrOfCols[L_u8Counter], DIO_INPUT);
    	MDIO_voidSetPinValue(KEYPAD_PORT, G_u8ArrOfCols[L_u8Counter], DIO_HIGH);
    }
}

u8 KEYPAD_u8GetPressedKey(void)
{
    u8 L_u8KeyValue = KEY_NOT_PRESSED;
    u8 L_u8RowCounter;
    u8 L_u8ColCounter;
    u8 L_u8PinValue;
    u8 L_u8Flag = Flag_DOWN;

    for (L_u8RowCounter = 0; L_u8RowCounter < ROW_NO; L_u8RowCounter++)
    {
        MDIO_voidSetPinValue(KEYPAD_PORT, G_u8ArrOfRows[L_u8RowCounter], DIO_LOW);
        _delay_ms(1); /* Settling time */

        for (L_u8ColCounter = 0; L_u8ColCounter < COL_NO; L_u8ColCounter++)
        {
            L_u8PinValue = MDIO_PinstatusGetPinValue(KEYPAD_PORT, G_u8ArrOfCols[L_u8ColCounter]);
            if (L_u8PinValue == KEYPAD_PRESSED)
            {
                _delay_ms(KEYPAD_DEBOUNCE_DELAY); /* Press Debounce */
                L_u8PinValue = MDIO_PinstatusGetPinValue(KEYPAD_PORT, G_u8ArrOfCols[L_u8ColCounter]);
                if (L_u8PinValue == KEYPAD_PRESSED)
                {
                    /* Wait until the key is released */
                    while (MDIO_PinstatusGetPinValue(KEYPAD_PORT, G_u8ArrOfCols[L_u8ColCounter]) == KEYPAD_PRESSED);
                    _delay_ms(KEYPAD_DEBOUNCE_DELAY); /* Release Debounce */

                    L_u8KeyValue = Global_u8ArrOfKeyValues[L_u8RowCounter][L_u8ColCounter];
                    L_u8Flag = Flag_UP;
                    break;
                }
            }
        }

        MDIO_voidSetPinValue(KEYPAD_PORT, G_u8ArrOfRows[L_u8RowCounter], DIO_HIGH);

        if (L_u8Flag == Flag_UP)
        {
            break;
        }
    }

    if (L_u8Flag == Flag_DOWN)
    {
        _delay_ms(10);
    }

    return L_u8KeyValue;
}
