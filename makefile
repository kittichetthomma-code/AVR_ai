# Microcontroller & Clock Settings
MCU     = atmega328p
F_CPU   = 16000000UL

# Programmer Settings (Example: Arduino Uno bootloader)
PROGRAMMER = arduino
PORT       = /dev/ttyACM0
BAUD       = 115200

# Project Files
TARGET  = i2c_sample
SOURCES = $(wildcard *.c driver/i2c_master.c driver/timer.c driver/adc.c display/liquid_crystal_i2c.c)
OBJECTS = $(SOURCES:.c=.o)

# Toolchain
CC      = .\avr8-gnu-toolchain-win32_x86_64\bin\avr-gcc.exe
OBJCOPY = .\avr8-gnu-toolchain-win32_x86_64\bin\avr-objcopy.exe
SIZE    = .\avr8-gnu-toolchain-win32_x86_64\bin\avr-size.exe   
AVRDUDE = avrdude

# Compiler & Linker Flags
CFLAGS  = -mmcu=$(MCU) -DF_CPU=$(F_CPU) -Os -Wall -Wextra -std=gnu99
LDFLAGS = -mmcu=$(MCU)

# Default target: build the hex file
all: $(TARGET).hex

# Compile C source files to object files
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Link object files into an ELF binary
$(TARGET).elf: $(OBJECTS)
	$(CC) $(LDFLAGS) $(OBJECTS) -o $@

# Convert ELF binary to Intel HEX format
$(TARGET).hex: $(TARGET).elf
	$(OBJCOPY) -O ihex -R .eeprom $< $@

# Display flash and RAM usage
size: $(TARGET).elf
	$(SIZE) -C --mcu=$(MCU) $(TARGET).elf

# Upload the HEX file to the microcontroller
flash: $(TARGET).hex
	$(AVRDUDE) -c $(PROGRAMMER) -p $(MCU) -P $(PORT) -b $(BAUD) -U flash:w:$(TARGET).hex:i

# Remove generated build files
clean:
	-del /Q  .\display\*.o .\driver\*.o *.o *.elf *.hex 2>NUL

.PHONY: all size flash clean
