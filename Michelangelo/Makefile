# ==================================
# Toolchain selection
# ==================================

ifeq ($(HOST_BUILD),1)

	CC := gcc
	LD := ld
	AS := nasm
	GRUB := grub2-mkrescue

	CFLAGS := -c \
		-ffreestanding \
		-fno-stack-protector \
		-fno-pie \
		-fno-pic \
		-m64 \
		-O0 \
		-Wall \
		-Wextra \
		-D__is_libk

	LDFLAGS := -nostdlib -n

else

	CC := x86_64-elf-gcc
	LD := x86_64-elf-ld
	AS := nasm
	GRUB := grub-mkrescue

	CFLAGS := -c \
		-ffreestanding \
		-m64 \
		-O0 \
		-Wall \
		-Wextra \
		-D__is_libk

	LDFLAGS := -n

endif

# ==================================
# Source discovery
# ==================================

kernel_source_files := $(shell find src/impl/kernel -name '*.c')
kernel_object_files := $(patsubst src/impl/kernel/%.c,build/kernel/%.o,$(kernel_source_files))

x86_64_c_source_files := $(shell find src/impl/x86_64 -name '*.c')
x86_64_c_object_files := $(patsubst src/impl/x86_64/%.c,build/x86_64/%.o,$(x86_64_c_source_files))

x86_64_asm_source_files := $(shell find src/impl/x86_64 -name '*.asm')
x86_64_asm_object_files := $(patsubst src/impl/x86_64/%.asm,build/x86_64/%.o,$(x86_64_asm_source_files))

x86_64_object_files := $(x86_64_c_object_files) $(x86_64_asm_object_files)

# ==================================
# Build rules
# ==================================

$(kernel_object_files): build/kernel/%.o : src/impl/kernel/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -I src/intf $< -o $@

$(x86_64_c_object_files): build/x86_64/%.o : src/impl/x86_64/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -I src/intf $< -o $@

$(x86_64_asm_object_files): build/x86_64/%.o : src/impl/x86_64/%.asm
	@mkdir -p $(dir $@)
	$(AS) -f elf64 $< -o $@

# ==================================
# Build kernel binary + ISO
# ==================================

.PHONY: build-x86_64
build-x86_64: $(kernel_object_files) $(x86_64_object_files)
	@mkdir -p dist/x86_64

	$(LD) $(LDFLAGS) \
		-o dist/x86_64/kernel.bin \
		-T targets/x86_64/linker.ld \
		$(kernel_object_files) \
		$(x86_64_object_files)

	cp dist/x86_64/kernel.bin targets/x86_64/iso/boot/kernel.bin

	$(GRUB) \
		/usr/lib/grub/i386-pc \
		-o dist/x86_64/kernel.iso \
		targets/x86_64/iso

.PHONY: build
build: build-x86_64

# ==================================
# Run in QEMU
# ==================================

.PHONY: run
run: build
	qemu-system-x86_64 \
		-cdrom dist/x86_64/kernel.iso

# ==================================
# Clean
# ==================================

.PHONY: clean
clean:
	rm -rf build
	rm -rf dist
	rm -f targets/x86_64/iso/boot/kernel.bin

	find src/impl/kernel -name '*.o' -delete 2>/dev/null || true
	find src/impl/x86_64 -name '*.o' -delete 2>/dev/null || true

	@echo "Clean complete."

# ==================================
# Debug
# ==================================

.PHONY: debug
debug:
	@echo ""
	@echo "Compiler:"
	@echo "$(CC)"
	@echo ""
	@echo "Kernel sources:"
	@echo "$(kernel_source_files)"
	@echo ""
	@echo "Kernel objects:"
	@echo "$(kernel_object_files)"
	@echo ""
	@echo "x86_64 C sources:"
	@echo "$(x86_64_c_source_files)"
	@echo ""
	@echo "x86_64 ASM sources:"
	@echo "$(x86_64_asm_source_files)"
	@echo ""
	@echo "x86_64 objects:"
	@echo "$(x86_64_object_files)"
	@echo ""

# ==================================
# Toolchain info
# ==================================

.PHONY: info
info:
	@echo "CC      = $(CC)"
	@echo "LD      = $(LD)"
	@echo "AS      = $(AS)"
	@echo "CFLAGS  = $(CFLAGS)"
	@echo "LDFLAGS = $(LDFLAGS)"