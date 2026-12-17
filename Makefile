# Native 32-bit ILP32 (-m32) Linux SDL2 port build for Guimo.
#
# Compiles upstream decompilation TUs directly from ../guimo-decomp-public/src/
# (override via UPSTREAM_DIR=...), preferring m32/overrides/<relpath> where present,
# linked with m32/compat/*.c, m32/data/*.c, src/hal/hal_sdl2.c, and src/hal/hal_rec.c.
#
# Usage:
#   make -j$(nproc)
#   make san -j$(nproc)
#   make clean

SHELL := /bin/bash
CC    := gcc
CXX   := g++
AR    := ar

UPSTREAM_DIR ?= $(shell \
	for d in ../guimo-decomp-public ../guimo-decomp-5th; do \
		if [ -d "$$d/src" ]; then echo "$$d"; exit 0; fi; \
	done)

ifeq ($(UPSTREAM_DIR),)
$(error Could not locate ../guimo-decomp-public/src; clone guimo-decomp-public next to this repo or pass UPSTREAM_DIR=/path/to/guimo-decomp-public)
endif

UP_SRC := $(UPSTREAM_DIR)/src

ifeq ($(SAN),1)
BUILD_DIR    := m32/build/san
BIN          := m32/build/guimo_san
OPT_FLAGS    := -O1 -g -fsanitize=address,undefined -fno-omit-frame-pointer
UP_SAN_FLAGS := -fno-sanitize=alignment
SAN_LD       := -fsanitize=address,undefined
else
BUILD_DIR    := m32/build
BIN          := $(BUILD_DIR)/guimo
OPT_FLAGS    := -O2
UP_SAN_FLAGS :=
SAN_LD       :=
endif

COMMON_M32  := -m32 -fno-pic -fno-pie -fno-strict-aliasing -fwrapv -fno-delete-null-pointer-checks -MMD -MP
UP_CFLAGS   := $(COMMON_M32) $(OPT_FLAGS) $(UP_SAN_FLAGS) -Im32/compat/include
UP_CXXFLAGS := $(COMMON_M32) $(OPT_FLAGS) $(UP_SAN_FLAGS) -fno-exceptions -fno-rtti -fpermissive -Wno-narrowing -Im32/compat/include
PORT_CFLAGS := $(COMMON_M32) $(OPT_FLAGS) -std=c11 -Wall -Wextra -Werror -Iinclude -Im32/compat/include

SDL_CFLAGS  := -I/usr/include/SDL2 -idirafter /usr/include/x86_64-linux-gnu -D_REENTRANT
SDL_LIBS    := /usr/lib/i386-linux-gnu/libSDL2-2.0.so.0 -Wl,-rpath,/usr/lib/i386-linux-gnu
LDFLAGS     := -m32 -no-pie $(SAN_LD)

# Excluded upstream directories (DOS boot, libc, data/text blobs, scaffold)
EXCL_DIRS := bss crt0 cwsd stub npxsetup libcident libwrite main tier \
             g1 g20 g66 g69 g70 g71 g72 g73 g74 g75 gdata gtext link

# Excluded duplicate slices
EXCL_FILES := \
	g2e/probe_inline.c \
	g2e/variants.c \
	to/to_1cd34.c \
	to/to_2ba94.c \
	to/to_2cf14.c \
	g61/g61_420d0.c \
	g25/g27spr4c2cc.c \
	g64/g64_9144.c

# DOS/hardware/IRQ/SB/timer TUs implemented in m32/compat/djgpp_shim.c
COMPAT_REPLACED_TUS := \
	g16/g16.c \
	g29/g29_5ecbc.c \
	g61/g61_5e698.cpp \
	g61/g61_5e9ec.cpp \
	g61/g61_65208.cpp \
	g64/g64_5e368.cpp \
	g64/g64_5f34c.c \
	g64/g64_65148.c \
	g64/g64_65368.cpp \
	g64/g64_65448.c \
	g64/g64_654a8.c \
	g64/g64_65508.c \
	g64/g64_65b80.c \
	to/to_65438.c \
	to/to_92f4.c

FIND_EXCL_DIRS := $(foreach d,$(EXCL_DIRS),! -path '$(UP_SRC)/$(d)/*')
UP_ALL_RELS := $(shell find $(UP_SRC) \( -name '*.c' -o -name '*.cpp' \) $(FIND_EXCL_DIRS) | sed 's|^$(UP_SRC)/||' | sort)
OVR_RELS    := $(shell [ -d m32/overrides ] && find m32/overrides \( -name '*.c' -o -name '*.cpp' \) | sed 's|^m32/overrides/||' | sort)

SKIP_RELS      := $(EXCL_FILES) $(COMPAT_REPLACED_TUS)
UP_ACTIVE_RELS := $(filter-out $(SKIP_RELS),$(UP_ALL_RELS))
ACTIVE_RELS    := $(sort $(UP_ACTIVE_RELS) $(OVR_RELS))

GAME_OBJS   := $(patsubst %,$(BUILD_DIR)/obj/game/%.o,$(ACTIVE_RELS))
COMPAT_SRCS := $(sort $(wildcard m32/compat/*.c))
DATA_SRCS   := $(sort $(wildcard m32/data/*.c))
COMPAT_OBJS := $(patsubst m32/compat/%.c,$(BUILD_DIR)/obj/compat/%.o,$(COMPAT_SRCS))
DATA_OBJS   := $(patsubst m32/data/%.c,$(BUILD_DIR)/obj/data/%.o,$(DATA_SRCS))
HAL_OBJS    := $(BUILD_DIR)/obj/hal/hal_sdl2.o $(BUILD_DIR)/obj/hal/hal_rec.o

GAME_LIB    := $(BUILD_DIR)/libguimo_game_m32.a
SYM_LD      := $(BUILD_DIR)/sym_aliases_m32.ld
TRAMP_S     := $(BUILD_DIR)/libc_trampolines_m32.S
TRAMP_O     := $(BUILD_DIR)/obj/libc_trampolines_m32.o

DEPS := $(GAME_OBJS:.o=.d) $(COMPAT_OBJS:.o=.d) $(DATA_OBJS:.o=.d) $(HAL_OBJS:.o=.d)

.PHONY: all san info clean

all: $(BIN)

san:
	+$(MAKE) SAN=1 UPSTREAM_DIR="$(UPSTREAM_DIR)" m32/build/guimo_san

info:
	@echo "UPSTREAM_DIR=$(UPSTREAM_DIR)"
	@echo "GAME_OBJS=$(words $(GAME_OBJS)) (overrides=$(words $(OVR_RELS)))"
	@echo "COMPAT_OBJS=$(words $(COMPAT_OBJS)) DATA_OBJS=$(words $(DATA_OBJS)) HAL_OBJS=$(words $(HAL_OBJS))"

.SECONDEXPANSION:

$(BUILD_DIR)/obj/game/%.c.o: $$(if $$(wildcard m32/overrides/$$*.c),m32/overrides/$$*.c,$(UP_SRC)/$$*.c)
	@mkdir -p $(dir $@)
	@if grep -q 'extern "C"' $<; then \
		$(CXX) $(UP_CXXFLAGS) -x c++ -c $< -o $@; \
	else \
		$(CC) $(UP_CFLAGS) -c $< -o $@; \
	fi

$(BUILD_DIR)/obj/game/%.cpp.o: $$(if $$(wildcard m32/overrides/$$*.cpp),m32/overrides/$$*.cpp,$(UP_SRC)/$$*.cpp)
	@mkdir -p $(dir $@)
	$(CXX) $(UP_CXXFLAGS) -c $< -o $@

$(BUILD_DIR)/obj/compat/%.o: m32/compat/%.c
	@mkdir -p $(dir $@)
	$(CC) $(PORT_CFLAGS) -c $< -o $@

$(BUILD_DIR)/obj/data/%.o: m32/data/%.c
	@mkdir -p $(dir $@)
	$(CC) $(PORT_CFLAGS) -c $< -o $@

$(BUILD_DIR)/obj/hal/hal_sdl2.o: src/hal/hal_sdl2.c
	@mkdir -p $(dir $@)
	$(CC) $(PORT_CFLAGS) $(SDL_CFLAGS) -c $< -o $@

$(BUILD_DIR)/obj/hal/hal_rec.o: src/hal/hal_rec.c
	@mkdir -p $(dir $@)
	$(CC) $(PORT_CFLAGS) -c $< -o $@

$(GAME_LIB): $(GAME_OBJS)
	@mkdir -p $(dir $@)
	rm -f $@
	$(AR) rcs $@ $(GAME_OBJS)

$(SYM_LD): $(GAME_OBJS) $(COMPAT_OBJS) $(DATA_OBJS) $(HAL_OBJS) build/gen_syms.py
	@mkdir -p $(dir $@)
	python3 build/gen_syms.py --upstream "$(UPSTREAM_DIR)" \
		--out-ld $(SYM_LD) --out-tramp $(TRAMP_S) \
		$(GAME_OBJS) $(COMPAT_OBJS) $(DATA_OBJS) $(HAL_OBJS)

$(TRAMP_S): $(SYM_LD)
	@test -f $@

$(TRAMP_O): $(TRAMP_S)
	@mkdir -p $(dir $@)
	$(CC) -m32 -fno-pic -fno-pie -c $< -o $@

$(BIN): $(HAL_OBJS) $(COMPAT_OBJS) $(DATA_OBJS) $(GAME_LIB) $(TRAMP_O) $(SYM_LD)
	@mkdir -p $(dir $@)
	$(CC) $(LDFLAGS) $(HAL_OBJS) $(COMPAT_OBJS) $(DATA_OBJS) \
		-Wl,--whole-archive $(GAME_LIB) -Wl,--no-whole-archive \
		$(TRAMP_O) $(SYM_LD) -o $@ $(SDL_LIBS) -lm
	@file $@

clean:
	rm -rf m32/build

-include $(DEPS)
