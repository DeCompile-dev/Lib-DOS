ASM = nasm
CC = gcc
LD = ld

ASMFLAGS = -f elf32
CFLAGS = -m32 -ffreestanding -nostdlib -fno-pie -c -Isrc/kernel -Isrc/public
LDFLAGS = -m elf_i386 -T linker.ld

BUILD_DIR = Build
SRC_DIR = src

SRCS_C = $(shell find $(SRC_DIR)/kernel -name "*.c" ! -name "kernel.c")
SRCS_ASM = $(shell find $(SRC_DIR)/kernel -name "*.asm")

KERNEL_ENTRY_C = $(SRC_DIR)/kernel/kernel.c
KERNEL_ENTRY_OBJ = $(BUILD_DIR)/kernel/kernel.o

OBJS = $(patsubst $(SRC_DIR)/%.c, $(BUILD_DIR)/%.o, $(SRCS_C))
OBJS += $(patsubst $(SRC_DIR)/%.asm, $(BUILD_DIR)/%.o, $(SRCS_ASM))

BOOTLOADER_SRC = $(SRC_DIR)/bootloader/load_kernel.asm
BOOTLOADER_BIN = $(BUILD_DIR)/bootloader.bin
KERNEL_BIN = $(BUILD_DIR)/kernel.bin
OUTPUT = $(BUILD_DIR)/lib-dos.bin

all: $(OUTPUT)

$(OUTPUT): $(BOOTLOADER_BIN) $(KERNEL_BIN)
	cat $(BOOTLOADER_BIN) $(KERNEL_BIN) > $(OUTPUT)
	truncate -s %512 $(OUTPUT)

$(BOOTLOADER_BIN): $(BOOTLOADER_SRC)
	@mkdir -p $(@D)
	$(ASM) -f bin $(BOOTLOADER_SRC) -o $(BOOTLOADER_BIN)

$(KERNEL_BIN): $(KERNEL_ENTRY_OBJ) $(OBJS)
	$(LD) $(LDFLAGS) -o $(KERNEL_BIN) $(KERNEL_ENTRY_OBJ) $(OBJS)

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) $< -o $@

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.asm
	@mkdir -p $(@D)
	$(ASM) $(ASMFLAGS) $< -o $@

clean:
	rm -rf $(BUILD_DIR)

run: $(OUTPUT)
	qemu-system-i386 -drive format=raw,file=$(OUTPUT) -serial stdio