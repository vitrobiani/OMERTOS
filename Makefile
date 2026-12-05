PROG_NAME := blinky
# ---------- Toolchain ----------
CROSS   := arm-none-eabi-
CC      := $(CROSS)gcc
LD      := $(CROSS)gcc
OBJCOPY := $(CROSS)objcopy
SIZE    := $(CROSS)size

# ---------- Directories ----------
SRC_DIR    := src
OBJ_DIR    := obj
TARGET_DIR := target

# ---------- Target ----------
TARGET := $(TARGET_DIR)/$(PROG_NAME)

# ---------- Chip-specific ----------
CPU := -mcpu=cortex-m4 -mthumb
FPU := -mfpu=fpv4-sp-d16 -mfloat-abi=hard

# ---------- Compile flags ----------
CFLAGS  := $(CPU) $(FPU)
CFLAGS  += -Og -g3
CFLAGS  += -Wall -Wextra -pedantic -Wstrict-prototypes
CFLAGS  += -ffunction-sections -fdata-sections
CFLAGS  += -std=c11
CFLAGS  += -I. -I$(SRC_DIR)
CFLAGS  += -DSTM32WB55xx

# ---------- Link flags ----------
LDSCRIPT := stm32wb55xx_flash_cm4.ld
LDFLAGS  := $(CPU) $(FPU)
LDFLAGS  += -T $(LDSCRIPT)
LDFLAGS  += -nostartfiles --specs=nosys.specs
LDFLAGS  += -Wl,--gc-sections
LDFLAGS  += -Wl,-Map=$(TARGET).map

# ---------- Auto-organize ----------
# Files to keep at project root even if they are .c / .h (vendor headers, etc.)
# Per-project knob: edit this list when porting the Makefile elsewhere.
AUTO_ORG_EXCLUDE := stm32wb55xx.h

# Make dirs + sweep any stray .c/.h at root into $(SRC_DIR).
# Runs at parse time (via $(shell ...)) so freshly-moved files are visible
# to the $(wildcard ...) below in the SAME make invocation.
_SETUP := $(shell \
    mkdir -p $(SRC_DIR) $(OBJ_DIR) $(TARGET_DIR); \
    for f in $(filter-out $(AUTO_ORG_EXCLUDE),$(wildcard *.c *.h)); do \
        mv -n "$$f" $(SRC_DIR)/ 2>/dev/null; \
    done)

# ---------- Sources ----------
# Recursive wildcard so src/libs/*.c, src/foo/bar/*.c etc. are picked up.
rwildcard = $(wildcard $(1)$(2)) $(foreach d,$(wildcard $(1)*),$(call rwildcard,$(d)/,$(2)))
SRCS := $(call rwildcard,$(SRC_DIR)/,*.c)
ASMS := $(call rwildcard,$(SRC_DIR)/,*.S)
OBJS := $(patsubst $(SRC_DIR)/%.c,$(OBJ_DIR)/%.o,$(SRCS))
OBJS += $(patsubst $(SRC_DIR)/%.S,$(OBJ_DIR)/%.o,$(ASMS))

# ---------- Default ----------
all: $(TARGET).bin

# ---------- Rules ----------
# mkdir -p $(dir $@) so nested paths (obj/libs/, obj/foo/bar/) are created on demand.
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.S
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

$(TARGET).elf: $(OBJS) $(LDSCRIPT) | $(TARGET_DIR)
	$(LD) $(LDFLAGS) $(OBJS) -o $@
	$(SIZE) $@

$(TARGET).bin: $(TARGET).elf
	$(OBJCOPY) -O binary $< $@

$(OBJ_DIR) $(TARGET_DIR):
	@mkdir -p $@

flash: $(TARGET).bin
	st-flash write $< 0x08000000

clean:
	rm -rf $(OBJ_DIR) $(TARGET_DIR)

.PHONY: all flash clean
