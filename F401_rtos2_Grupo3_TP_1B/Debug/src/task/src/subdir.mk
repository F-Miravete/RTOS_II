################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (11.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../src/task/src/task_button.c \
../src/task/src/task_sys.c \
../src/task/src/task_timer.c 

OBJS += \
./src/task/src/task_button.o \
./src/task/src/task_sys.o \
./src/task/src/task_timer.o 

C_DEPS += \
./src/task/src/task_button.d \
./src/task/src/task_sys.d \
./src/task/src/task_timer.d 


# Each subdirectory must supply rules for building sources it contributes
src/task/src/%.o src/task/src/%.su src/task/src/%.cyclo: ../src/task/src/%.c src/task/src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F401xE -c -I"C:/Users/z002m07j/git/repository/SOTR_II/F401_rtos2_Grupo3_TP_1B/src/app/inc" -I"C:/Users/z002m07j/git/repository/SOTR_II/F401_rtos2_Grupo3_TP_1B/src/hal/inc" -I"C:/Users/z002m07j/git/repository/SOTR_II/F401_rtos2_Grupo3_TP_1B/src/lib/inc" -I"C:/Users/z002m07j/git/repository/SOTR_II/F401_rtos2_Grupo3_TP_1B/src/task/inc" -I../Core/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F4xx/Include -I../Drivers/CMSIS/Include -I../Middlewares/Third_Party/FreeRTOS/Source/include -I../Middlewares/Third_Party/FreeRTOS/Source/CMSIS_RTOS -I../Middlewares/Third_Party/FreeRTOS/Source/portable/GCC/ARM_CM4F -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-src-2f-task-2f-src

clean-src-2f-task-2f-src:
	-$(RM) ./src/task/src/task_button.cyclo ./src/task/src/task_button.d ./src/task/src/task_button.o ./src/task/src/task_button.su ./src/task/src/task_sys.cyclo ./src/task/src/task_sys.d ./src/task/src/task_sys.o ./src/task/src/task_sys.su ./src/task/src/task_timer.cyclo ./src/task/src/task_timer.d ./src/task/src/task_timer.o ./src/task/src/task_timer.su

.PHONY: clean-src-2f-task-2f-src

