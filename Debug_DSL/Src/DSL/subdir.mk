################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Src/DSL/dc5_DisplayConst.c \
../Src/DSL/dc5_DSL_Globals.c \
../Src/DSL/dc5_DSL_IntensityCal.c \
../Src/DSL/dc5_LightCtrl.c 

OBJS += \
./Src/DSL/dc5_DisplayConst.o \
./Src/DSL/dc5_DSL_Globals.o \
./Src/DSL/dc5_DSL_IntensityCal.o \
./Src/DSL/dc5_LightCtrl.o 

C_DEPS += \
./Src/DSL/dc5_DisplayConst.d \
./Src/DSL/dc5_DSL_Globals.d \
./Src/DSL/dc5_DSL_IntensityCal.d \
./Src/DSL/dc5_LightCtrl.d 


# Each subdirectory must supply rules for building sources it contributes
Src/DSL/%.o Src/DSL/%.su Src/DSL/%.cyclo: ../Src/DSL/%.c Src/DSL/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m33 -std=gnu11 -g3 -DDEBUG -DDEBUG_MODE -DSTM32H503xx -DCOMPILATION_FOR__DSL -c -I../Inc -I../Drivers/CMSIS/Device/ST/STM32H5xx/Include -I../Drivers/CMSIS/Include -I../Inc/Bootloader -I../Inc/DSL -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Src-2f-DSL

clean-Src-2f-DSL:
	-$(RM) ./Src/DSL/dc5_DisplayConst.cyclo ./Src/DSL/dc5_DisplayConst.d ./Src/DSL/dc5_DisplayConst.o ./Src/DSL/dc5_DisplayConst.su ./Src/DSL/dc5_DSL_Globals.cyclo ./Src/DSL/dc5_DSL_Globals.d ./Src/DSL/dc5_DSL_Globals.o ./Src/DSL/dc5_DSL_Globals.su ./Src/DSL/dc5_DSL_IntensityCal.cyclo ./Src/DSL/dc5_DSL_IntensityCal.d ./Src/DSL/dc5_DSL_IntensityCal.o ./Src/DSL/dc5_DSL_IntensityCal.su ./Src/DSL/dc5_LightCtrl.cyclo ./Src/DSL/dc5_LightCtrl.d ./Src/DSL/dc5_LightCtrl.o ./Src/DSL/dc5_LightCtrl.su

.PHONY: clean-Src-2f-DSL

