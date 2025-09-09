################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (10.3-2021.10)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Application/User/mlib/MemLib.c \
../Application/User/mlib/StrLib.c \
../Application/User/mlib/UsrCmdlnp.c \
../Application/User/mlib/app_rs232.c \
../Application/User/mlib/crc.c \
../Application/User/mlib/ethernet.c \
../Application/User/mlib/msg.c \
../Application/User/mlib/rbuff.c \
../Application/User/mlib/timer.c 

OBJS += \
./Application/User/mlib/MemLib.o \
./Application/User/mlib/StrLib.o \
./Application/User/mlib/UsrCmdlnp.o \
./Application/User/mlib/app_rs232.o \
./Application/User/mlib/crc.o \
./Application/User/mlib/ethernet.o \
./Application/User/mlib/msg.o \
./Application/User/mlib/rbuff.o \
./Application/User/mlib/timer.o 

C_DEPS += \
./Application/User/mlib/MemLib.d \
./Application/User/mlib/StrLib.d \
./Application/User/mlib/UsrCmdlnp.d \
./Application/User/mlib/app_rs232.d \
./Application/User/mlib/crc.d \
./Application/User/mlib/ethernet.d \
./Application/User/mlib/msg.d \
./Application/User/mlib/rbuff.d \
./Application/User/mlib/timer.d 


# Each subdirectory must supply rules for building sources it contributes
Application/User/mlib/%.o Application/User/mlib/%.su: ../Application/User/mlib/%.c Application/User/mlib/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m7 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F746xx -DSTM32_THREAD_SAFE_STRATEGY=2 -c -I../../Core/Inc -I../../Drivers/STM32F7xx_HAL_Driver/Inc -I../../Drivers/STM32F7xx_HAL_Driver/Inc/Legacy -I../../Middlewares/Third_Party/FreeRTOS/Source/include -I../../Middlewares/Third_Party/FreeRTOS/Source/CMSIS_RTOS_V2 -I../../Middlewares/Third_Party/FreeRTOS/Source/portable/GCC/ARM_CM7/r0p1 -I../../Drivers/CMSIS/Device/ST/STM32F7xx/Include -I../../Drivers/CMSIS/Include -I../Application/User/ThreadSafe -I../Application/User/mlib -I../Application/User/W5300 -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Application-2f-User-2f-mlib

clean-Application-2f-User-2f-mlib:
	-$(RM) ./Application/User/mlib/MemLib.d ./Application/User/mlib/MemLib.o ./Application/User/mlib/MemLib.su ./Application/User/mlib/StrLib.d ./Application/User/mlib/StrLib.o ./Application/User/mlib/StrLib.su ./Application/User/mlib/UsrCmdlnp.d ./Application/User/mlib/UsrCmdlnp.o ./Application/User/mlib/UsrCmdlnp.su ./Application/User/mlib/app_rs232.d ./Application/User/mlib/app_rs232.o ./Application/User/mlib/app_rs232.su ./Application/User/mlib/crc.d ./Application/User/mlib/crc.o ./Application/User/mlib/crc.su ./Application/User/mlib/ethernet.d ./Application/User/mlib/ethernet.o ./Application/User/mlib/ethernet.su ./Application/User/mlib/msg.d ./Application/User/mlib/msg.o ./Application/User/mlib/msg.su ./Application/User/mlib/rbuff.d ./Application/User/mlib/rbuff.o ./Application/User/mlib/rbuff.su ./Application/User/mlib/timer.d ./Application/User/mlib/timer.o ./Application/User/mlib/timer.su

.PHONY: clean-Application-2f-User-2f-mlib

