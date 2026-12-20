################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Src/Bootloader/dc5_Boot_Disp.c \
../Src/Bootloader/dc5_Boot_Flash.c \
../Src/Bootloader/dc5_Boot_Fnc.c \
../Src/Bootloader/dc5_Boot_Glob.c \
../Src/Bootloader/dc5_Boot_Init.c \
../Src/Bootloader/dc5_Boot_Main.c \
../Src/Bootloader/dc5_Boot_Rdm.c \
../Src/Bootloader/dc5_Boot_UART.c 

OBJS += \
./Src/Bootloader/dc5_Boot_Disp.o \
./Src/Bootloader/dc5_Boot_Flash.o \
./Src/Bootloader/dc5_Boot_Fnc.o \
./Src/Bootloader/dc5_Boot_Glob.o \
./Src/Bootloader/dc5_Boot_Init.o \
./Src/Bootloader/dc5_Boot_Main.o \
./Src/Bootloader/dc5_Boot_Rdm.o \
./Src/Bootloader/dc5_Boot_UART.o 

C_DEPS += \
./Src/Bootloader/dc5_Boot_Disp.d \
./Src/Bootloader/dc5_Boot_Flash.d \
./Src/Bootloader/dc5_Boot_Fnc.d \
./Src/Bootloader/dc5_Boot_Glob.d \
./Src/Bootloader/dc5_Boot_Init.d \
./Src/Bootloader/dc5_Boot_Main.d \
./Src/Bootloader/dc5_Boot_Rdm.d \
./Src/Bootloader/dc5_Boot_UART.d 


# Each subdirectory must supply rules for building sources it contributes
Src/Bootloader/%.o Src/Bootloader/%.su Src/Bootloader/%.cyclo: ../Src/Bootloader/%.c Src/Bootloader/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m33 -std=gnu11 -g3 -DDEBUG -DDEBUG_MODE -DSTM32H503xx -DCOMPILATION_FOR__DSL -c -I../Inc -I../Drivers/CMSIS/Device/ST/STM32H5xx/Include -I../Drivers/CMSIS/Include -I../Inc/Bootloader -I../Inc/DSL -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Src-2f-Bootloader

clean-Src-2f-Bootloader:
	-$(RM) ./Src/Bootloader/dc5_Boot_Disp.cyclo ./Src/Bootloader/dc5_Boot_Disp.d ./Src/Bootloader/dc5_Boot_Disp.o ./Src/Bootloader/dc5_Boot_Disp.su ./Src/Bootloader/dc5_Boot_Flash.cyclo ./Src/Bootloader/dc5_Boot_Flash.d ./Src/Bootloader/dc5_Boot_Flash.o ./Src/Bootloader/dc5_Boot_Flash.su ./Src/Bootloader/dc5_Boot_Fnc.cyclo ./Src/Bootloader/dc5_Boot_Fnc.d ./Src/Bootloader/dc5_Boot_Fnc.o ./Src/Bootloader/dc5_Boot_Fnc.su ./Src/Bootloader/dc5_Boot_Glob.cyclo ./Src/Bootloader/dc5_Boot_Glob.d ./Src/Bootloader/dc5_Boot_Glob.o ./Src/Bootloader/dc5_Boot_Glob.su ./Src/Bootloader/dc5_Boot_Init.cyclo ./Src/Bootloader/dc5_Boot_Init.d ./Src/Bootloader/dc5_Boot_Init.o ./Src/Bootloader/dc5_Boot_Init.su ./Src/Bootloader/dc5_Boot_Main.cyclo ./Src/Bootloader/dc5_Boot_Main.d ./Src/Bootloader/dc5_Boot_Main.o ./Src/Bootloader/dc5_Boot_Main.su ./Src/Bootloader/dc5_Boot_Rdm.cyclo ./Src/Bootloader/dc5_Boot_Rdm.d ./Src/Bootloader/dc5_Boot_Rdm.o ./Src/Bootloader/dc5_Boot_Rdm.su ./Src/Bootloader/dc5_Boot_UART.cyclo ./Src/Bootloader/dc5_Boot_UART.d ./Src/Bootloader/dc5_Boot_UART.o ./Src/Bootloader/dc5_Boot_UART.su

.PHONY: clean-Src-2f-Bootloader

