################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
S_SRCS += \
../Startup/startup_stm32h503cbtx.s 

C_SRCS += \
../Startup/syscalls.c \
../Startup/sysmem.c \
../Startup/system_stm32h5xx.c 

OBJS += \
./Startup/startup_stm32h503cbtx.o \
./Startup/syscalls.o \
./Startup/sysmem.o \
./Startup/system_stm32h5xx.o 

S_DEPS += \
./Startup/startup_stm32h503cbtx.d 

C_DEPS += \
./Startup/syscalls.d \
./Startup/sysmem.d \
./Startup/system_stm32h5xx.d 


# Each subdirectory must supply rules for building sources it contributes
Startup/%.o: ../Startup/%.s Startup/subdir.mk
	arm-none-eabi-gcc -mcpu=cortex-m33 -g3 -DDEBUG -DDEBUG_MODE -DCOMPILATION_FOR__DWL -c -x assembler-with-cpp -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-sp-d16 -mfloat-abi=hard -mthumb -o "$@" "$<"
Startup/%.o Startup/%.su Startup/%.cyclo: ../Startup/%.c Startup/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m33 -std=gnu11 -g3 -DDEBUG -DDEBUG_MODE -DSTM32H503xx -DCOMPILATION_FOR__DWL -c -I../Inc -I../Drivers/CMSIS/Device/ST/STM32H5xx/Include -I../Drivers/CMSIS/Include -I../Inc/Bootloader -I../Inc/DWL -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Startup

clean-Startup:
	-$(RM) ./Startup/startup_stm32h503cbtx.d ./Startup/startup_stm32h503cbtx.o ./Startup/syscalls.cyclo ./Startup/syscalls.d ./Startup/syscalls.o ./Startup/syscalls.su ./Startup/sysmem.cyclo ./Startup/sysmem.d ./Startup/sysmem.o ./Startup/sysmem.su ./Startup/system_stm32h5xx.cyclo ./Startup/system_stm32h5xx.d ./Startup/system_stm32h5xx.o ./Startup/system_stm32h5xx.su

.PHONY: clean-Startup

