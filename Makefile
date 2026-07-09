# =============================================================================
# GCC (arm-none-eabi) build for the TPM Oil Meter firmware (GD32F303CCT6A).
#
# This Makefile provides a command-line / CI-friendly build on Linux/macOS as
# an alternative to the Keil MDK project in MDK-ARM/. It compiles the exact
# same sources using the GNU startup file shipped in the repo and produces
# an ELF plus HEX and BIN images.
#
#   make            # build build/TPM_OilMeter.{elf,hex,bin}
#   make size       # print section sizes of the ELF
#   make clean      # remove the build directory
# =============================================================================

TARGET  := TPM_OilMeter
BUILDDIR := build

# ---- Toolchain -------------------------------------------------------------
PREFIX  ?= arm-none-eabi-
CC      := $(PREFIX)gcc
OBJCOPY := $(PREFIX)objcopy
SIZE    := $(PREFIX)size

# ---- MCU / architecture ----------------------------------------------------
CPU     := -mcpu=cortex-m4
FPU     := -mfpu=fpv4-sp-d16
FLOAT   := -mfloat-abi=hard
MCUFLAGS := $(CPU) -mthumb $(FPU) $(FLOAT)

# ---- Preprocessor defines (mirrors the Keil project) -----------------------
DEFS    := -DUSE_STDPERIPH_DRIVER -DGD32F30X_HD

# ---- Include paths ---------------------------------------------------------
INCLUDES := \
    -IUser \
    -IBSP \
    -IApplication \
    -IFirmware/CMSIS \
    -IFirmware/CMSIS/GD/GD32F30x/Include \
    -IFirmware/GD32F30x_standard_peripheral/Include

# ---- Sources ---------------------------------------------------------------
C_SOURCES := \
    $(wildcard User/*.c) \
    $(wildcard BSP/*.c) \
    $(wildcard Application/*.c) \
    $(wildcard Firmware/GD32F30x_standard_peripheral/Source/*.c) \
    Firmware/CMSIS/GD/GD32F30x/Source/system_gd32f30x.c \
    Firmware/CMSIS/GD/GD32F30x/Source/GNU/startup_gd32f303x_hd.c

LDSCRIPT := GCC/gd32f303cc_flash.ld

# ---- Flags -----------------------------------------------------------------
OPT     ?= -Og
CFLAGS  := $(MCUFLAGS) $(DEFS) $(INCLUDES) $(OPT) -g3 \
           -Wall -ffunction-sections -fdata-sections -fno-common \
           -std=gnu11
CFLAGS  += -MMD -MP

LDFLAGS := $(MCUFLAGS) -T$(LDSCRIPT) \
           --specs=nano.specs --specs=nosys.specs \
           -Wl,--gc-sections -Wl,--print-memory-usage \
           -Wl,-Map=$(BUILDDIR)/$(TARGET).map

# ---- Object files ----------------------------------------------------------
OBJECTS := $(addprefix $(BUILDDIR)/,$(C_SOURCES:.c=.o))
DEPS    := $(OBJECTS:.o=.d)

# ---- Rules -----------------------------------------------------------------
.PHONY: all size clean

all: $(BUILDDIR)/$(TARGET).elf $(BUILDDIR)/$(TARGET).hex $(BUILDDIR)/$(TARGET).bin size

$(BUILDDIR)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILDDIR)/$(TARGET).elf: $(OBJECTS)
	@mkdir -p $(dir $@)
	$(CC) $(OBJECTS) $(LDFLAGS) -o $@

$(BUILDDIR)/%.hex: $(BUILDDIR)/%.elf
	$(OBJCOPY) -O ihex $< $@

$(BUILDDIR)/%.bin: $(BUILDDIR)/%.elf
	$(OBJCOPY) -O binary -S $< $@

size: $(BUILDDIR)/$(TARGET).elf
	$(SIZE) $<

clean:
	rm -rf $(BUILDDIR)

-include $(DEPS)
