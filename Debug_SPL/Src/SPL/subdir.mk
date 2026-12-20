################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Src/SPL/dc5_DisplayConst.c \
../Src/SPL/dc5_LightCtrl.c \
../Src/SPL/dc5_SPL_Globals.c 

OBJS += \
./Src/SPL/dc5_DisplayConst.o \
./Src/SPL/dc5_LightCtrl.o \
./Src/SPL/dc5_SPL_Globals.o 

C_DEPS += \
./Src/SPL/dc5_DisplayConst.d \
./Src/SPL/dc5_LightCtrl.d \
./Src/SPL/dc5_SPL_Globals.d 


# Each subdirectory must supply rules for building sources it contributes
Src/SPL/%.o Src/SPL/%.su Src/SPL/%.cyclo: ../Src/SPL/%.c Src/SPL/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m33 -std=gnu11 -g3 -DDEBUG -DDEBUG_MODE -DSTM32H503xx -DCOMPILATION_FOR__SPL -c -I../Inc -I../Drivers/CMSIS/Device/ST/STM32H5xx/Include -I../Drivers/CMSIS/Include -I../Inc/Bootloader -I../Inc/SPL -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Src-2f-SPL

clean-Src-2f-SPL:
	-$(RM) ./Src/SPL/dc5_DisplayConst.cyclo ./Src/SPL/dc5_DisplayConst.d ./Src/SPL/dc5_DisplayConst.o ./Src/SPL/dc5_DisplayConst.su ./Src/SPL/dc5_LightCtrl.cyclo ./Src/SPL/dc5_LightCtrl.d ./Src/SPL/dc5_LightCtrl.o ./Src/SPL/dc5_LightCtrl.su ./Src/SPL/dc5_SPL_Globals.cyclo ./Src/SPL/dc5_SPL_Globals.d ./Src/SPL/dc5_SPL_Globals.o ./Src/SPL/dc5_SPL_Globals.su

.PHONY: clean-Src-2f-SPL

