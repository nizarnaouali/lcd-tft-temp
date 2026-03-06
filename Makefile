TARGET := temp_lcd
CC := arm-none-eabi-gcc
OBJCOPY := arm-none-eabi-objcopy
SIZE := arm-none-eabi-size

CFLAGS := -mcpu=cortex-m4 -mthumb -std=c11 -Os -ffreestanding -fno-builtin -Wall -Wextra -Werror
CFLAGS += -Iincs -Idrivers/inc
LDFLAGS := -Tstm32f429.ld -nostdlib -Wl,--gc-sections

SRCS := \
	srcs/main.c \
	srcs/system.c \
	srcs/startup_stm32f429xx.c \
	drivers/src/rcc.c \
	drivers/src/gpio.c \
	drivers/src/adc.c \
	drivers/src/spi.c \
	drivers/src/lcd.c \
	drivers/src/font5x7.c

OBJS := $(SRCS:.c=.o)

all: $(TARGET).elf $(TARGET).bin

$(TARGET).elf: $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) $(LDFLAGS) -o $@
	$(SIZE) $@

$(TARGET).bin: $(TARGET).elf
	$(OBJCOPY) -O binary $< $@

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET).elf $(TARGET).bin

.PHONY: all clean
