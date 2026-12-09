################################################################################
# Automatically-generated file. Do not edit!
################################################################################

-include ../makefile.init

RM := rm -rf

# All of the sources participating in the build are defined here
-include sources.mk
-include Mcal/USART/subdir.mk
-include Mcal/Timer1/subdir.mk
-include Mcal/Timer0/subdir.mk
-include Mcal/TWI/subdir.mk
-include Mcal/SPI/subdir.mk
-include Mcal/GIE/subdir.mk
-include Mcal/EXTI/subdir.mk
-include Mcal/DIO/subdir.mk
-include Mcal/ADC/subdir.mk
-include Hal/SevSeg/subdir.mk
-include Hal/MIC/subdir.mk
-include Hal/LED/subdir.mk
-include Hal/LCD/subdir.mk
-include Hal/KPD/subdir.mk
-include Hal/DCMotor/subdir.mk
-include Hal/Buzzer/subdir.mk
-include Hal/Button/subdir.mk
-include App/TrafficLightApp/subdir.mk
-include App/MicTest/subdir.mk
-include App/ADCTest/subdir.mk
-include subdir.mk
-include objects.mk

ifneq ($(MAKECMDGOALS),clean)
ifneq ($(strip $(ASM_DEPS)),)
-include $(ASM_DEPS)
endif
ifneq ($(strip $(S_DEPS)),)
-include $(S_DEPS)
endif
ifneq ($(strip $(S_UPPER_DEPS)),)
-include $(S_UPPER_DEPS)
endif
ifneq ($(strip $(C_DEPS)),)
-include $(C_DEPS)
endif
endif

-include ../makefile.defs

# Add inputs and outputs from these tool invocations to the build variables 
LSS += \
Audio_Recorder.lss \

FLASH_IMAGE += \
Audio_Recorder.hex \

SIZEDUMMY += \
sizedummy \


# All Target
all: Audio_Recorder.elf secondary-outputs

# Tool invocations
Audio_Recorder.elf: $(OBJS) $(USER_OBJS)
	@echo 'Building target: $@'
	@echo 'Invoking: AVR C Linker'
	avr-gcc -Wl,-Map,Audio_Recorder.map -mmcu=atmega32 -o "Audio_Recorder.elf" $(OBJS) $(USER_OBJS) $(LIBS)
	@echo 'Finished building target: $@'
	@echo ' '

Audio_Recorder.lss: Audio_Recorder.elf
	@echo 'Invoking: AVR Create Extended Listing'
	-avr-objdump -h -S Audio_Recorder.elf  >"Audio_Recorder.lss"
	@echo 'Finished building: $@'
	@echo ' '

Audio_Recorder.hex: Audio_Recorder.elf
	@echo 'Create Flash image (ihex format)'
	-avr-objcopy -R .eeprom -R .fuse -R .lock -R .signature -O ihex Audio_Recorder.elf  "Audio_Recorder.hex"
	@echo 'Finished building: $@'
	@echo ' '

sizedummy: Audio_Recorder.elf
	@echo 'Invoking: Print Size'
	-avr-size --format=avr --mcu=atmega32 Audio_Recorder.elf
	@echo 'Finished building: $@'
	@echo ' '

# Other Targets
clean:
	-$(RM) $(FLASH_IMAGE)$(ELFS)$(OBJS)$(ASM_DEPS)$(S_DEPS)$(SIZEDUMMY)$(S_UPPER_DEPS)$(LSS)$(C_DEPS) Audio_Recorder.elf
	-@echo ' '

secondary-outputs: $(LSS) $(FLASH_IMAGE) $(SIZEDUMMY)

.PHONY: all clean dependents
.SECONDARY:

-include ../makefile.targets
