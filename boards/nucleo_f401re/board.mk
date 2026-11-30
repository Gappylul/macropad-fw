FAMILY      := f4
MCU_FLAGS   := -mcpu=cortex-m4 -mthumb -mfpu=fpv4-sp-d16 -mfloat-abi=hard
DEFS        := -DSTM32F401xE
OPENOCD_CFG := -f interface/stlink.cfg -f target/stm32f4x.cfg