# make            build every theme into dist/<theme>-home/, ready to copy to a reader
# make catalog    also refresh catalog.json, the list the reader shows
# make check      validate the plugin, the catalog and dist/
# Needs a dessen checkout (the version your firmware uses) and a RISC-V GCC.
DESSEN  ?= ../dessen
RISCV   ?= riscv32-esp-elf-
SDK      = $(DESSEN)/sdk
THEMES   = $(notdir $(patsubst %/,%,$(wildcard themes/*/)))
CFLAGS   = -march=rv32im -mabi=ilp32 -Os -ffreestanding -nostdlib -mno-relax -fno-tree-loop-distribute-patterns \
           -Wall -Wno-unused-function -Wno-unused-variable $(if $(PREVIEW),-DTHEME_PREVIEW)

all: $(THEMES:%=dist/%-home/app.bin)

dist/%-home/app.bin: themes/%/theme.c themes/%/manifest.json common/theme.h
	@mkdir -p $(@D) build
	$(RISCV)gcc $(CFLAGS) -I$(SDK) -Icommon -Ithemes/$* -T $(SDK)/app.ld -Wl,--no-warn-rwx-segments \
	  $(SDK)/crt0.S $(SDK)/rt.c $< -o build/$*.elf
	$(RISCV)objcopy -O binary build/$*.elf $@
	cp themes/$*/manifest.json $(@D)/

catalog: all
	python3 tools/catalog.py

check:
	python3 tools/catalog.py --check

clean:
	rm -rf build dist

.PHONY: all catalog check clean
.SECONDARY:
