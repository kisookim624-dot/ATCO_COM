################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (10.3-2021.10)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Application/User/W5300/MW_dhcp.c \
../Application/User/W5300/MW_socket.c \
../Application/User/W5300/MW_w5300.c \
../Application/User/W5300/MW_wizchip_conf.c \
../Application/User/W5300/loopback.c \
../Application/User/W5300/multicast.c \
../Application/User/W5300/ping.c 

OBJS += \
./Application/User/W5300/MW_dhcp.o \
./Application/User/W5300/MW_socket.o \
./Application/User/W5300/MW_w5300.o \
./Application/User/W5300/MW_wizchip_conf.o \
./Application/User/W5300/loopback.o \
./Application/User/W5300/multicast.o \
./Application/User/W5300/ping.o 

C_DEPS += \
./Application/User/W5300/MW_dhcp.d \
./Application/User/W5300/MW_socket.d \
./Application/User/W5300/MW_w5300.d \
./Application/User/W5300/MW_wizchip_conf.d \
./Application/User/W5300/loopback.d \
./Application/User/W5300/multicast.d \
./Application/User/W5300/ping.d 


# Each subdirectory must supply rules for building sources it contributes
Application/User/W5300/%.o Application/User/W5300/%.su: ../Application/User/W5300/%.c Application/User/W5300/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m7 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F746xx -DSTM32_THREAD_SAFE_STRATEGY=2 -c -I../../Core/Inc -I../../Drivers/STM32F7xx_HAL_Driver/Inc -I../../Drivers/STM32F7xx_HAL_Driver/Inc/Legacy -I../../Middlewares/Third_Party/FreeRTOS/Source/include -I../../Middlewares/Third_Party/FreeRTOS/Source/CMSIS_RTOS_V2 -I../../Middlewares/Third_Party/FreeRTOS/Source/portable/GCC/ARM_CM7/r0p1 -I../../Drivers/CMSIS/Device/ST/STM32F7xx/Include -I../../Drivers/CMSIS/Include -I../Application/User/ThreadSafe -I../Application/User/mlib -I../Application/User/W5300 -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Application-2f-User-2f-W5300

clean-Application-2f-User-2f-W5300:
	-$(RM) ./Application/User/W5300/MW_dhcp.d ./Application/User/W5300/MW_dhcp.o ./Application/User/W5300/MW_dhcp.su ./Application/User/W5300/MW_socket.d ./Application/User/W5300/MW_socket.o ./Application/User/W5300/MW_socket.su ./Application/User/W5300/MW_w5300.d ./Application/User/W5300/MW_w5300.o ./Application/User/W5300/MW_w5300.su ./Application/User/W5300/MW_wizchip_conf.d ./Application/User/W5300/MW_wizchip_conf.o ./Application/User/W5300/MW_wizchip_conf.su ./Application/User/W5300/loopback.d ./Application/User/W5300/loopback.o ./Application/User/W5300/loopback.su ./Application/User/W5300/multicast.d ./Application/User/W5300/multicast.o ./Application/User/W5300/multicast.su ./Application/User/W5300/ping.d ./Application/User/W5300/ping.o ./Application/User/W5300/ping.su

.PHONY: clean-Application-2f-User-2f-W5300

