BOARD ?= nucleo_f401re
include boards/$(BOARD)/board.mk

BUILD := build/$(BOARD)
SRCS := $(wildcard src/*.c) $(wildcard core/*.c) $(wildcard core/$(FAMILY)/*.c) \
        $(wildcard drivers/*.c) $(wildcard drivers/$(FAMILY)/*.c) \
        $(wildcard boards/$(BOARD)/*.c)
OBJS  := $(SRCS:%.c=$(BUILD)/%.o)

INCS  := -Iinclude -Iboards/$(BOARD) \
         -Ivendor/cmsis_core/CMSIS/Core/Include \
         -Ivendor/cmsis_device_$(FAMILY)/Include

CFLAGS  := $(MCU_FLAGS) $(DEFS) $(INCS) -Os -g3 -Wall -Wextra \
           -ffunction-sections -fdata-sections -MMD -MP
LDFLAGS := $(MCU_FLAGS) -Tlinker/common.ld -Lboards/$(BOARD) -Wl,--gc-sections \
           -Wl,-Map=$(BUILD)/fw.map --specs=nano.specs --specs=nosys.specs -nostartfiles

CC := arm-none-eabi-gcc

all: $(BUILD)/fw.elf

$(BUILD)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/fw.elf: $(OBJS)
	$(CC) $(LDFLAGS) $^ -o $@
	arm-none-eabi-size $@

flash: $(BUILD)/fw.elf
	openocd $(OPENOCD_CFG) -c "program $< verify reset exit"

clean:
	rm -rf build

compiledb:
	rm -rf $(BUILD)
	bear -- $(MAKE) BOARD=$(BOARD)

compiledb-all:
	rm -f compile_commands.json
	for b in nucleo_f401re macropad_g431; do \
	  rm -rf build/$$b; \
	  bear --append -- $(MAKE) BOARD=$$b || exit 1; \
	done

.PHONY: all flash clean compiledb compiledb-all

-include $(OBJS:.o=.d)