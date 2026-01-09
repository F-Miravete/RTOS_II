################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (11.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Core/app/src/app.c 

OBJS += \
./Core/app/src/app.o 

C_DEPS += \
./Core/app/src/app.d 


# Each subdirectory must supply rules for building sources it contributes
Core/app/src/%.o Core/app/src/%.su Core/app/src/%.cyclo: ../Core/app/src/%.c Core/app/src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F401xE -c -I../Core/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc/Legacy -I../Middlewares/Third_Party/FreeRTOS/Source/include -I../Middlewares/Third_Party/FreeRTOS/Source/CMSIS_RTOS -I../Middlewares/Third_Party/FreeRTOS/Source/portable/GCC/ARM_CM4F -I../Drivers/CMSIS/Device/ST/STM32F4xx/Include -I../Drivers/CMSIS/Include -I"C:/Users/z002m07j/git/repository/RTOS_II/TP3_problema2/Core/app" -I"C:/Users/z002m07j/git/repository/RTOS_II/TP3_problema2/Core/app/inc" -I"C:/Users/z002m07j/git/repository/RTOS_II/TP3_problema2/Core/task" -I"C:/Users/z002m07j/git/repository/RTOS_II/TP3_problema2/Core/task/inc" -I"C:/Users/z002m07j/git/repository/RTOS_II/TP3_problema2/Core/app/drivers" -I"C:/Users/z002m07j/git/repository/RTOS_II/TP3_problema2/Core/app/drivers/inc" -I"C:/Users/z002m07j/git/repository/RTOS_II/TP3_problema2/Core/app/drivers/src" -I"C:/Users/z002m07j/git/repository/RTOS_II/TP3_problema2/Core/app/utils/inc" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Core-2f-app-2f-src

clean-Core-2f-app-2f-src:
	-$(RM) ./Core/app/src/app.cyclo ./Core/app/src/app.d ./Core/app/src/app.o ./Core/app/src/app.su

.PHONY: clean-Core-2f-app-2f-src

