################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../source/ADC_PROGRAM.c \
../source/DIO.c \
../source/EXTI_PROGAM.c \
../source/KEYPAD_PROGRAM.c \
../source/LCD_PROGRAM.c \
../source/TIMERS_PROGRAM.c \
../source/main.c 

OBJS += \
./source/ADC_PROGRAM.o \
./source/DIO.o \
./source/EXTI_PROGAM.o \
./source/KEYPAD_PROGRAM.o \
./source/LCD_PROGRAM.o \
./source/TIMERS_PROGRAM.o \
./source/main.o 

C_DEPS += \
./source/ADC_PROGRAM.d \
./source/DIO.d \
./source/EXTI_PROGAM.d \
./source/KEYPAD_PROGRAM.d \
./source/LCD_PROGRAM.d \
./source/TIMERS_PROGRAM.d \
./source/main.d 


# Each subdirectory must supply rules for building sources it contributes
source/%.o: ../source/%.c
	@echo 'Building file: $<'
	@echo 'Invoking: AVR Compiler'
	avr-gcc -Wall -g2 -gstabs -Os -fpack-struct -fshort-enums -ffunction-sections -fdata-sections -std=gnu99 -funsigned-char -funsigned-bitfields -mmcu=atmega32 -DF_CPU=8000000UL -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@)" -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


