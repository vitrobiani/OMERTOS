CROSS   := arm-none-eabi-
CC      := $(CROSS)gcc
LD      := $(CROSS)gcc
OBJCOPY := $(CROSS)objcopy
SIZE    := $(CROSS)size

# target spesific to the nucleo wb
CPU     := -mcpu=cortex-m4 -mthumb
FPU     := -mfpu=fpv4-sp-d16 -mfloat-abi=hard

CFLAGS  := $(CPU) $(FPU)
CFLAGS += -Og -g3              # debug-friendly optimization + full debug info
CFLAGS += -Wall -Wextra        # catch sketchy code
CFLAGS += -pedantic						 # if it won't bite me in the ass, sure
CFLAGS += -ffunction-sections  # each function in its own .text.foo section
CFLAGS += -fdata-sections      # each data item in its own .data.foo section
CFLAGS += -std=c11
CFLAGS += -I.                  # include path (so #include "stm32wb55xx.h" works)
CFLAGS += -DSTM32WB55xx        # CMSIS header uses this to select the chip variant

LDSCRIPT := stm32wb55xx_flash_cm4.ld
LDFLAGS  := $(CPU) $(FPU)
LDFLAGS += -T $(LDSCRIPT)
LDFLAGS += -nostartfiles          # we provide our own startup, don't use default
LDFLAGS += --specs=nosys.specs    # no OS = no system calls, provide stubs
LDFLAGS += -Wl,--gc-sections      # drop unused sections (pairs with -ffunction-sections)
LDFLAGS += -Wl,-Map=$(TARGET).map # produce a map file (super useful for debugging)

TARGET  = blinky
SRCS    = main.c startup_stm32wb55xx_cm4.c
OBJS    = $(SRCS:.c=.o)

all: $(TARGET).bin

$(TARGET).elf: $(OBJS) $(LDSCRIPT)
	$(LD) $(LDFLAGS) $(OBJS) -o $@
	$(SIZE) $@

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

$(TARGET).bin: $(TARGET).elf
	$(OBJCOPY) -O binary $< $@

flash: $(TARGET).bin
	st-flash write $< 0x08000000

clean:
	rm -f $(OBJS) $(TARGET).elf $(TARGET).bin $(TARGET).map

.PHONY: all flash clean
