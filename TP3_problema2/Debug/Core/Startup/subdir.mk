################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (11.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
S_SRCS += \
../Core/Startup/startup_stm32f401retx.s 

OBJS += \
./Core/Startup/startup_stm32f401retx.o 

S_DEPS += \
./Core/Startup/startup_stm32f401retx.d 


# Each subdirectory must supply rules for building sources it contributes
Core/Startup/%.o: ../Core/Startup/%.s Core/Startup/subdir.mk
	arm-none-eabi-gcc -mcpu=cortex-m4 -g3 -DDEBUG -c -I"C:/Users/z002m07j/git/repository/RTOS_II/TP3_problema2/Core/app" -I"C:/Users/z002m07j/git/repository/RTOS_II/TP3_problema2/Core/app/inc" -I"C:/Users/z002m07j/git/repository/RTOS_II/TP3_problema2/Core/task" -I"C:/Users/z002m07j/git/repository/RTOS_II/TP3_problema2/Core/task/inc" -I"C:/Users/z002m07j/git/repository/RTOS_II/TP3_problema2/Core/app/drivers" -I"C:/Users/z002m07j/git/repository/RTOS_II/TP3_problema2/Core/app/drivers/inc" -I"C:/Users/z002m07j/git/repository/RTOS_II/TP3_problema2/Core/app/drivers/src" -I"C:/Users/z002m07j/git/repository/RTOS_II/TP3_problema2/Core/app/utils/inc" -x assembler-with-cpp -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@" "$<"

clean: clean-Core-2f-Startup

clean-Core-2f-Startup:
	-$(RM) ./Core/Startup/startup_stm32f401retx.d ./Core/Startup/startup_stm32f401retx.o

.PHONY: clean-Core-2f-Startup

