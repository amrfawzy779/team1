/*
 * LCD_PROGRAM.c
 *
 *  Created on: Aug 22, 2026
 *      Author: Amr
 */
#include <util/delay.h>
#include "../include/LIB/STD_TYPES.h"
#include "../include/LIB/BIT_MATH.h"
#include "../include/MCAL/DIO/DIO_INTERFACE.h"

#include "../include/HAL/LCD/LCD_INTERFACE.h"
#include "../include/HAL/LCD/LCD_PRIVATE.h"
#include "../include/HAL/LCD/LCD_CFG.h"

void HLCD_voidInit(void)
{
	//Wait for more the 30ms
	_delay_ms(32);
	//FUNCTION Set Command
	HLCD_voidSendCommand(FUNCTION_SET);
	//wait for more than 39 us
	_delay_ms(1);
	//Display on/off control
	HLCD_voidSendCommand(DISPLAY_ON_OFF_CONTROL);
	//wait for more than 39 us
	_delay_ms(1);
	//Display Clear
	HLCD_voidSendCommand(DISPLAY_CLEAR);
	//wait for more than 1.53 ms
	_delay_ms(2);
	//Entry Mode Set
	HLCD_voidSendCommand(ENTRY_MODE_SET);

}

void HLCD_voidSendCommand(u8 A_u8Command)
{
	//RS -->0 ,RW --> 0
	MDIO_voidSetPinValue(LCD_CONTROL_PORT,LCD_RS_PIN,DIO_LOW);
	MDIO_voidSetPinValue(LCD_CONTROL_PORT,LCD_RW_PIN,DIO_LOW);

	//set data port with the command
	MDIO_voidSetPortValue(LCD_DATA_PORT,A_u8Command);

	//set pulse on E pin with 2ms delay

	MDIO_voidSetPinValue(LCD_CONTROL_PORT,LCD_E_PIN,DIO_HIGH);
	_delay_ms(2);
	MDIO_voidSetPinValue(LCD_CONTROL_PORT,LCD_E_PIN,DIO_LOW);
}

// display the char
void HLCD_voidSendData(u8 A_u8Data)
{
	//RS -->1 ,RW --> 0
	MDIO_voidSetPinValue(LCD_CONTROL_PORT,LCD_RS_PIN,DIO_HIGH);
	MDIO_voidSetPinValue(LCD_CONTROL_PORT,LCD_RW_PIN,DIO_LOW);

		//set data port with the command
	MDIO_voidSetPortValue(LCD_DATA_PORT,A_u8Data);

		//set pulse on E pin with 2ms delay
	MDIO_voidSetPinValue(LCD_CONTROL_PORT,LCD_E_PIN,DIO_HIGH);
		_delay_ms(2);
	MDIO_voidSetPinValue(LCD_CONTROL_PORT,LCD_E_PIN,DIO_LOW);
}
void LCD_voidWriteChar ( u8 Copy_u8Char )
{
    /* RS=1 because we send a Data not Command */
	MDIO_voidSetPinValue(LCD_CONTROL_PORT, LCD_RS_PIN, DIO_HIGH);
    /* RW=0 because we Write a Data not Read */
    MDIO_voidSetPinValue(LCD_CONTROL_PORT, LCD_RW_PIN, DIO_LOW);

    /* Send Data bits from MC PINS to LCD Data PINS */
    MDIO_voidSetPortValue(LCD_DATA_PORT,Copy_u8Char);
    /* Falling Edge on E PIN to make LCD Read This Data */
    MDIO_voidSetPinValue(LCD_CONTROL_PORT, LCD_E_PIN, DIO_HIGH);
    _delay_us(2);
    MDIO_voidSetPinValue(LCD_CONTROL_PORT, LCD_E_PIN, DIO_LOW);

    _delay_us(50);
}


void HLCD_voidSendString(u8 *A_Pu8String)
{
	while(*A_Pu8String>0)
	{
		HLCD_voidSendData(*A_Pu8String++);
	}
}

void HLCD_voidClearDisplay(void)
{
	//Display Clear
	HLCD_voidSendCommand(DISPLAY_CLEAR);
	//wait for more than 1.53 ms
	_delay_ms(2);
}

void HLCD_voidGoToPos(LCD_ROWS A_LcdRowNo , LCD_COLS  A_LcdColNo)
{
	switch(A_LcdRowNo)
	{
	case LCDROW1: HLCD_voidSendCommand(LCD_ROW1_ADDRESS + A_LcdColNo); break;
	case LCDROW2: HLCD_voidSendCommand(LCD_ROW1_ADDRESS + A_LcdColNo); break;
	default: break;
	}
	_delay_ms(1);
}

void HLCD_voidDisplayNumberUNSigned(u32 A_u32Number)
{
	u32 local_u32Number=1;
	if(A_u32Number==0)
	{
		HLCD_voidSendData('0');
	}
	while(A_u32Number != 0)
	{
		local_u32Number = ((local_u32Number*10)+(A_u32Number %10));
		A_u32Number/=10;
	}
	while(A_u32Number != 1)
	{
		HLCD_voidSendData((local_u32Number%10)+48);
		local_u32Number/=10;
	}
}

void LCD_voidWrite_s32Number ( s32 Copy_s32Number )
{
    /* Handle Zero Case */
    if (Copy_s32Number == 0) {
        LCD_voidWriteChar('0');
        return;
    }

    u32 Local_u32Number;

    /* Handle Negative Case Safely (Avoid Overflow if number is -2147483648) */
    if (Copy_s32Number < 0) {
        LCD_voidWriteChar('-');
        Local_u32Number = (u32)(-(s64)Copy_s32Number); /* Cast to s64 to prevent overflow when flipping sign */
    } else {
        Local_u32Number = (u32)Copy_s32Number;
    }

    u8 Arr[11]; /* Max 10 digits for u32 */
    u8 i = 0;

    /* Extract digits and store in array (reversed) */
    while (Local_u32Number > 0) {
        Arr[i] = (Local_u32Number % 10) + '0'; /* Convert to ASCII directly */
        Local_u32Number /= 10;
        i++;
    }

    /* Print the array in reverse order */
    i--;
    for(s16 j = i; j >= 0; j--) {
        LCD_voidWriteChar(Arr[j]);
    }
}





void HLCD_voidSendSpecialCharacter(u8 *A_pu8PatternArr, u8 A_u8PatternNumber,LCD_ROWS A_LcdRowNo,LCD_COLS A_LcdColNo)
{
	u8 local_u8CGRamAdderss;
	//calculate CGRam Address = Pattern No.*8
	local_u8CGRamAdderss = A_u8PatternNumber * 8;
	// data sheet say that the pin six is must be high
	SET_BIT(local_u8CGRamAdderss,6);
	//Send CGRam Write Command
	HLCD_voidSendCommand(local_u8CGRamAdderss);

	for(u8 i=0; i<8;i++)
	{
		HLCD_voidSendData(A_pu8PatternArr[i]);
	}
	//send go to position Command to the DDRam
	HLCD_voidGoToPos(A_LcdRowNo,A_LcdColNo);
	//display pattern
	HLCD_voidSendData(A_u8PatternNumber);
}






