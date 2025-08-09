# Makefile for the 89C52 Temperature Controller project
#
# Compiler: SDCC (Small Device C Compiler)
#

# --- Configuration ---
MCU = mcs51
TARGET = main
HEX_FILE = $(TARGET).hex
IHX_FILE = $(TARGET).ihx

# --- Source Files ---
C_SOURCES = main.c lcd.c keypad.c uart.c adc.c rtd.c
OBJS = $(C_SOURCES:.c=.rel)

# --- Compiler and Linker Flags ---
CC = sdcc
CFLAGS = --model-small
LDFLAGS =

# --- Build Rules ---
all: $(HEX_FILE)

%.rel: %.c
	$(CC) $(CFLAGS) -c $<

$(IHX_FILE): $(OBJS)
	$(CC) $(LDFLAGS) -o $@ $(OBJS)

$(HEX_FILE): $(IHX_FILE)
	packihx $< > $@

# --- Clean Rule ---
clean:
	rm -f *.rel *.lst *.map *.sym *.asm *.ihx *.hex

# --- Flash Rule ---
# This is a placeholder. You will need a programmer like 'sdcc-uc' or 'stcgal'
# and you might need to specify the port.
flash: $(HEX_FILE)
	@echo "This is a placeholder for flashing the device."
	@echo "You can use a tool like 'stcgal' or 'sdcc-uc'."
	@echo "Example: stcgal -P /dev/ttyUSB0 $(HEX_FILE)"

.PHONY: all clean flash
