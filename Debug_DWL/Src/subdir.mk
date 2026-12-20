################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Src/Buttons.c \
../Src/dc5_Adc.c \
../Src/dc5_ButtonFunctions.c \
../Src/dc5_Display.c \
../Src/dc5_Flash.c \
../Src/dc5_Functions.c \
../Src/dc5_Globals.c \
../Src/dc5_Initialization.c \
../Src/dc5_main.c \
../Src/dc5_OLED_286446p.c \
../Src/dc5_ProcessData.c \
../Src/dc5_Rdm.c \
../Src/dc5_RdmDef.c \
../Src/dc5_TaskMgr.c \
../Src/dc5_UART_Crmx.c \
../Src/dc5_UART_XLR.c \
../Src/dc5_Wifi_Crmx.c 

OBJS += \
./Src/Buttons.o \
./Src/dc5_Adc.o \
./Src/dc5_ButtonFunctions.o \
./Src/dc5_Display.o \
./Src/dc5_Flash.o \
./Src/dc5_Functions.o \
./Src/dc5_Globals.o \
./Src/dc5_Initialization.o \
./Src/dc5_main.o \
./Src/dc5_OLED_286446p.o \
./Src/dc5_ProcessData.o \
./Src/dc5_Rdm.o \
./Src/dc5_RdmDef.o \
./Src/dc5_TaskMgr.o \
./Src/dc5_UART_Crmx.o \
./Src/dc5_UART_XLR.o \
./Src/dc5_Wifi_Crmx.o 

C_DEPS += \
./Src/Buttons.d \
./Src/dc5_Adc.d \
./Src/dc5_ButtonFunctions.d \
./Src/dc5_Display.d \
./Src/dc5_Flash.d \
./Src/dc5_Functions.d \
./Src/dc5_Globals.d \
./Src/dc5_Initialization.d \
./Src/dc5_main.d \
./Src/dc5_OLED_286446p.d \
./Src/dc5_ProcessData.d \
./Src/dc5_Rdm.d \
./Src/dc5_RdmDef.d \
./Src/dc5_TaskMgr.d \
./Src/dc5_UART_Crmx.d \
./Src/dc5_UART_XLR.d \
./Src/dc5_Wifi_Crmx.d 


# Each subdirectory must supply rules for building sources it contributes
Src/%.o Src/%.su Src/%.cyclo: ../Src/%.c Src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m33 -std=gnu11 -g3 -DDEBUG -DDEBUG_MODE -DSTM32H503xx -DCOMPILATION_FOR__DWL -c -I../Inc -I../Drivers/CMSIS/Device/ST/STM32H5xx/Include -I../Drivers/CMSIS/Include -I../Inc/Bootloader -I../Inc/DWL -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Src

clean-Src:
	-$(RM) ./Src/Buttons.cyclo ./Src/Buttons.d ./Src/Buttons.o ./Src/Buttons.su ./Src/dc5_Adc.cyclo ./Src/dc5_Adc.d ./Src/dc5_Adc.o ./Src/dc5_Adc.su ./Src/dc5_ButtonFunctions.cyclo ./Src/dc5_ButtonFunctions.d ./Src/dc5_ButtonFunctions.o ./Src/dc5_ButtonFunctions.su ./Src/dc5_Display.cyclo ./Src/dc5_Display.d ./Src/dc5_Display.o ./Src/dc5_Display.su ./Src/dc5_Flash.cyclo ./Src/dc5_Flash.d ./Src/dc5_Flash.o ./Src/dc5_Flash.su ./Src/dc5_Functions.cyclo ./Src/dc5_Functions.d ./Src/dc5_Functions.o ./Src/dc5_Functions.su ./Src/dc5_Globals.cyclo ./Src/dc5_Globals.d ./Src/dc5_Globals.o ./Src/dc5_Globals.su ./Src/dc5_Initialization.cyclo ./Src/dc5_Initialization.d ./Src/dc5_Initialization.o ./Src/dc5_Initialization.su ./Src/dc5_main.cyclo ./Src/dc5_main.d ./Src/dc5_main.o ./Src/dc5_main.su ./Src/dc5_OLED_286446p.cyclo ./Src/dc5_OLED_286446p.d ./Src/dc5_OLED_286446p.o ./Src/dc5_OLED_286446p.su ./Src/dc5_ProcessData.cyclo ./Src/dc5_ProcessData.d ./Src/dc5_ProcessData.o ./Src/dc5_ProcessData.su ./Src/dc5_Rdm.cyclo ./Src/dc5_Rdm.d ./Src/dc5_Rdm.o ./Src/dc5_Rdm.su ./Src/dc5_RdmDef.cyclo ./Src/dc5_RdmDef.d ./Src/dc5_RdmDef.o ./Src/dc5_RdmDef.su ./Src/dc5_TaskMgr.cyclo ./Src/dc5_TaskMgr.d ./Src/dc5_TaskMgr.o ./Src/dc5_TaskMgr.su ./Src/dc5_UART_Crmx.cyclo ./Src/dc5_UART_Crmx.d ./Src/dc5_UART_Crmx.o ./Src/dc5_UART_Crmx.su ./Src/dc5_UART_XLR.cyclo ./Src/dc5_UART_XLR.d ./Src/dc5_UART_XLR.o ./Src/dc5_UART_XLR.su ./Src/dc5_Wifi_Crmx.cyclo ./Src/dc5_Wifi_Crmx.d ./Src/dc5_Wifi_Crmx.o ./Src/dc5_Wifi_Crmx.su

.PHONY: clean-Src

