TOOLCHAIN = riscv32-unknown-elf-

CC = $(TOOLCHAIN)gcc
LD = $(TOOLCHAIN)ld
OBJCOPY = $(TOOLCHAIN)objcopy
OBJDUMP = $(TOOLCHAIN)objdump

CFLAGS = -Wall -nostdlib -O3 -mabi=ilp32 -march=rv32imzicsr -fno-builtin -Iinclude

SOURCES = $(wildcard src/*.c)
OBJECTS = $(patsubst src/%.c,%.o,$(SOURCES))

LINKER = dtekv-script.lds

.PHONY: build clean

build: main.bin

%.o: src/%.c
	$(CC) $(CFLAGS) -c $< -o $@

boot.o: boot.S
	$(CC) $(CFLAGS) -c $< -o $@

main.elf: $(OBJECTS) boot.o $(LINKER)
	$(LD) -o $@ -T $(LINKER) $(OBJECTS) softfloat.a

main.bin: main.elf
	$(OBJCOPY) --output-target binary $< $@
	$(OBJDUMP) -D $< > $<.txt

clean:
	rm -f *.o *.elf *.bin *.txt


# Desktop testing
HOST_CC = gcc
TEST_CFLAGS = -Wall -Wextra -Werror -Iinclude

GAME_TEST_SOURCES = src/game.c src/player.c \
                   src/collision.c src/level.c src/input.c

.PHONY: test test-clean

test:
	$(HOST_CC) $(TEST_CFLAGS) -DGRAPHICS_TEST \
		tests/test_graphics.c src/graphics.c \
		src/level.c src/player.c -o test_graphics
	./test_graphics

	$(HOST_CC) $(TEST_CFLAGS) -DINPUT_TEST \
		tests/test_input.c src/input.c -o test_input
	./test_input

	$(HOST_CC) $(TEST_CFLAGS) \
		tests/test_level.c src/level.c src/player.c -o test_level
	./test_level

	$(HOST_CC) $(TEST_CFLAGS) \
		tests/test_player.c src/player.c -o test_player
	./test_player

	$(HOST_CC) $(TEST_CFLAGS) \
		tests/test_collision.c src/collision.c src/player.c -o test_collision
	./test_collision

	$(HOST_CC) $(TEST_CFLAGS) -DINPUT_TEST \
		tests/test_game.c $(GAME_TEST_SOURCES) -o test_game
	./test_game

	$(HOST_CC) $(TEST_CFLAGS) -DINPUT_TEST \
		tests/test_playability.c $(GAME_TEST_SOURCES) -o test_playability
	./test_playability

	$(HOST_CC) $(TEST_CFLAGS) -fsyntax-only src/main.c

	@echo ""
	@echo "========================================"
	@echo "All test suites and syntax checks passed!"
	@echo "========================================"

test-clean:
	rm -f test_graphics test_input test_level \
		test_player test_collision test_game test_playability