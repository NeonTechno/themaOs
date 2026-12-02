# Thema OS — top-level build
TARGET          := x86_64-elf
# Debian 13 (trixie) no longer ships gcc-x86_64-elf, so the default is the
# host gcc/ld pair with freestanding flags; override to use a cross-prefix
# (e.g. `make CC=x86_64-elf-gcc LD=x86_64-elf-ld`).
CC              ?= gcc
AS              := nasm
LD              ?= ld
# freestanding: same flags a cross-compiler applies for a raw x86_64-elf
# target (no red zone, kernel code model, no PIE, no libc).
CFLAGS          := -std=c17 -ffreestanding -nostdlib -m64 -mno-red-zone -Wall -Wextra \
                   -O2 -fno-stack-protector -fno-pic -fno-pie -mcmodel=kernel \
                   -fno-omit-frame-pointer
ASFLAGS         := -f elf64
LDFLAGS         := -nostdlib -static -z max-page-size=0x1000

BUILD           := build
KERNEL_ELF      := $(BUILD)/kernel.elf
ISO             := $(BUILD)/thema.iso
LIMINE_PROTO    := src/boot/limine-c-protocol

KERNEL_SRCS_C   := src/kernel/core/kernel.c \
                   src/kernel/core/console.c \
                   src/kernel/core/panic.c
KERNEL_SRCS_S   := src/boot/boot.s
KERNEL_OBJS     := $(patsubst src/%.c,$(BUILD)/obj/%.o,$(KERNEL_SRCS_C)) \
                   $(patsubst src/%.s,$(BUILD)/obj/%.o,$(KERNEL_SRCS_S))

CINCLUDES      := -Isrc/kernel/include -I$(LIMINE_PROTO)

.PHONY: all kernel iso run debug test clean toolchain

all: kernel

kernel: $(KERNEL_ELF)

$(KERNEL_ELF): $(KERNEL_OBJS) src/boot/link.ld
	$(LD) $(LDFLAGS) -T src/boot/link.ld -o $@ $(KERNEL_OBJS)

$(BUILD)/obj/%.o: src/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(CINCLUDES) -c $< -o $@

$(BUILD)/obj/%.o: src/%.s
	@mkdir -p $(dir $@)
	$(AS) $(ASFLAGS) $< -o $@

iso: $(KERNEL_ELF)
	./tools/build_iso.sh

run: iso
	./tools/run_qemu.sh

test: iso
	./tools/test_boot.sh

debug: iso
	qemu-system-x86_64 -cdrom $(ISO) -serial stdio -s -S &
	$(TARGET)-gdb $(KERNEL_ELF)

toolchain:
	@echo "See docs/DEVELOPMENT.md — Debian/Ubuntu packages, Limine fetch,"
	@echo "and optional Rust target x86_64-unknown-none."

clean:
	rm -rf $(BUILD)
