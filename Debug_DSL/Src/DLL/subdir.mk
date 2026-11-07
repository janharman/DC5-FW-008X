################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Src/DLL/dc7_DLL_Globals.c \
../Src/DLL/dc7_DLL_IntensityCal.c \
../Src/DLL/dc7_DisplayConst.c \
../Src/DLL/dc7_LightCtrl.c 

OBJS += \
./Src/DLL/dc7_DLL_Globals.o \
./Src/DLL/dc7_DLL_IntensityCal.o \
./Src/DLL/dc7_DisplayConst.o \
./Src/DLL/dc7_LightCtrl.o 

C_DEPS += \
./Src/DLL/dc7_DLL_Globals.d \
./Src/DLL/dc7_DLL_IntensityCal.d \
./Src/DLL/dc7_DisplayConst.d \
./Src/DLL/dc7_LightCtrl.d 


# Each subdirectory must supply rules for building sources it contributes
Src/DLL/%.o Src/DLL/%.su Src/DLL/%.cyclo: ../Src/DLL/%.c Src/DLL/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m33 -std=gnu11 -g3 -DDEBUG -DSTM32H503xx -DCOMPILATION_FOR__DSL -c -I../Inc -I../Drivers/CMSIS/Device/ST/STM32H5xx/Include -I../Drivers/CMSIS/Include -I"../Inc/DSL" -I../Inc/Bootloader -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Src-2f-DLL

clean-Src-2f-DLL:
	-$(RM) ./Src/DLL/dc7_DLL_Globals.cyclo ./Src/DLL/dc7_DLL_Globals.d ./Src/DLL/dc7_DLL_Globals.o ./Src/DLL/dc7_DLL_Globals.su ./Src/DLL/dc7_DLL_IntensityCal.cyclo ./Src/DLL/dc7_DLL_IntensityCal.d ./Src/DLL/dc7_DLL_IntensityCal.o ./Src/DLL/dc7_DLL_IntensityCal.su ./Src/DLL/dc7_DisplayConst.cyclo ./Src/DLL/dc7_DisplayConst.d ./Src/DLL/dc7_DisplayConst.o ./Src/DLL/dc7_DisplayConst.su ./Src/DLL/dc7_LightCtrl.cyclo ./Src/DLL/dc7_LightCtrl.d ./Src/DLL/dc7_LightCtrl.o ./Src/DLL/dc7_LightCtrl.su

.PHONY: clean-Src-2f-DLL

