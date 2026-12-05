# Makefile
# Based on the IS1500 course build configuration.
# Adapted by Filip Rönström and Edward Åsbrink.

# RISC-V cross-compilation toolchain
TOOLCHAIN = riscv32-unknown-elf-

CC = $(TOOLCHAIN)gcc
LD = $(TOOLCHAIN)ld
OBJCOPY = $(TOOLCHAIN)objcopy
OBJDUMP = $(TOOLCHAIN)objdump

# Compiler configuration for the 32-bit RISC-V target.
# Uses optimization level O3 without the standard library.
OPT ?= -O3

CFLAGS = -Wall -nostdlib $(OPT) -mabi=ilp32 -march=rv32imzicsr -fno-builtin -Iinclude
LIBGCC = $(shell $(CC) $(CFLAGS) -print-libgcc-file-name)

# Automatically discover C source files and derive object filenames.
SOURCES = $(wildcard src/*.c)
OBJECTS = $(patsubst src/%.c,%.o,$(SOURCES))

LINKER = dtekv-script.lds

.PHONY: build clean

build: main.bin

# Compile individual C source files into object files.
%.o: src/%.c
	$(CC) $(CFLAGS) -c $< -o $@

# Assemble the processor startup and interrupt handling code.
boot.o: boot.S
	$(CC) $(CFLAGS) -c $< -o $@

# Link the program using the DTEK-V memory layout
# and supporting software floating-point library.
main.elf: $(OBJECTS) boot.o $(LINKER)
	$(LD) -o $@ -T $(LINKER) $(OBJECTS) softfloat.a $(LIBGCC)

# Generate the raw executable binary for DTEK-V
# and a disassembly listing for inspection.
main.bin: main.elf
	$(OBJCOPY) --output-target binary $< $@
	$(OBJDUMP) -D $< > $<.txt

clean:
	rm -f *.o *.elf *.bin *.txt *.elf.txt


