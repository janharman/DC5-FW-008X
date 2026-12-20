################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Src/DWL/dc5_DisplayConst.c \
../Src/DWL/dc5_DWL_Globals.c \
../Src/DWL/dc5_LightCtrl.c 

OBJS += \
./Src/DWL/dc5_DisplayConst.o \
./Src/DWL/dc5_DWL_Globals.o \
./Src/DWL/dc5_LightCtrl.o 

C_DEPS += \
./Src/DWL/dc5_DisplayConst.d \
./Src/DWL/dc5_DWL_Globals.d \
./Src/DWL/dc5_LightCtrl.d 


# Each subdirectory must supply rules for building sources it contributes
Src/DWL/%.o Src/DWL/%.su Src/DWL/%.cyclo: ../Src/DWL/%.c Src/DWL/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m33 -std=gnu11 -g3 -DDEBUG -DDEBUG_MODE -DSTM32H503xx -DCOMPILATION_FOR__DLL -c -I../Inc -I../Drivers/CMSIS/Device/ST/STM32H5xx/Include -I../Drivers/CMSIS/Include -I../Inc/Bootloader -I../Inc/DLL -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Src-2f-DWL

clean-Src-2f-DWL:
	-$(RM) ./Src/DWL/dc5_DisplayConst.cyclo ./Src/DWL/dc5_DisplayConst.d ./Src/DWL/dc5_DisplayConst.o ./Src/DWL/dc5_DisplayConst.su ./Src/DWL/dc5_DWL_Globals.cyclo ./Src/DWL/dc5_DWL_Globals.d ./Src/DWL/dc5_DWL_Globals.o ./Src/DWL/dc5_DWL_Globals.su ./Src/DWL/dc5_LightCtrl.cyclo ./Src/DWL/dc5_LightCtrl.d ./Src/DWL/dc5_LightCtrl.o ./Src/DWL/dc5_LightCtrl.su

.PHONY: clean-Src-2f-DWL

