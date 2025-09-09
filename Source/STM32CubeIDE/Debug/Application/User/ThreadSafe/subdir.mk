################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (10.3-2021.10)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Application/User/ThreadSafe/newlib_lock_glue.c 

OBJS += \
./Application/User/ThreadSafe/newlib_lock_glue.o 

C_DEPS += \
./Application/User/ThreadSafe/newlib_lock_glue.d 


# Each subdirectory must supply rules for building sources it contributes
Application/User/ThreadSafe/%.o Application/User/ThreadSafe/%.su: ../Application/User/ThreadSafe/%.c Application/User/ThreadSafe/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m7 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F746xx -DSTM32_THREAD_SAFE_STRATEGY=2 -c -I../../Core/Inc -I../../Drivers/STM32F7xx_HAL_Driver/Inc -I../../Drivers/STM32F7xx_HAL_Driver/Inc/Legacy -I../../Middlewares/Third_Party/FreeRTOS/Source/include -I../../Middlewares/Third_Party/FreeRTOS/Source/CMSIS_RTOS_V2 -I../../Middlewares/Third_Party/FreeRTOS/Source/portable/GCC/ARM_CM7/r0p1 -I../../Drivers/CMSIS/Device/ST/STM32F7xx/Include -I../../Drivers/CMSIS/Include -I../Application/User/ThreadSafe -I../Application/User/mlib -I../Application/User/W5300 -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Application-2f-User-2f-ThreadSafe

clean-Application-2f-User-2f-ThreadSafe:
	-$(RM) ./Application/User/ThreadSafe/newlib_lock_glue.d ./Application/User/ThreadSafe/newlib_lock_glue.o ./Application/User/ThreadSafe/newlib_lock_glue.su

.PHONY: clean-Application-2f-User-2f-ThreadSafe

