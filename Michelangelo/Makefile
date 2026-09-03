# Default CFLAGS:
CFLAGS?=-c -ffreestanding -m64 -O0

# Add mandatory options to CFLAGS:
CFLAGS:=$(CFLAGS) -Wall -Wextra -D__is_libk

# Kernel sources
kernel_source_files := $(shell find src/impl/kernel -name '*.c')
kernel_object_files := $(patsubst src/impl/kernel/%.c, build/kernel/%.o, $(kernel_source_files))

# x86_64 C sources
x86_64_c_source_files := $(shell find src/impl/x86_64 -name '*.c')
x86_64_c_object_files := $(patsubst src/impl/x86_64/%.c, build/x86_64/%.o, $(x86_64_c_source_files))

# x86_64 ASM sources
x86_64_asm_source_files := $(shell find src/impl/x86_64 -name '*.asm')
x86_64_asm_object_files := $(patsubst src/impl/x86_64/%.asm, build/x86_64/%.o, $(x86_64_asm_source_files))

# Combine all x86_64 objects
x86_64_object_files := $(x86_64_c_object_files) $(x86_64_asm_object_files)

# -----------------------
# Build rules
# -----------------------

# Kernel C files
$(kernel_object_files): build/kernel/%.o : src/impl/kernel/%.c
	mkdir -p $(dir $@) && \
	x86_64-elf-gcc $(CFLAGS) -I src/intf $< -o $@

# x86_64 C files
$(x86_64_c_object_files): build/x86_64/%.o : src/impl/x86_64/%.c
	mkdir -p $(dir $@) && \
	x86_64-elf-gcc $(CFLAGS) -I src/intf $< -o $@

# x86_64 ASM files
$(x86_64_asm_object_files): build/x86_64/%.o : src/impl/x86_64/%.asm
	mkdir -p $(dir $@) && \
	nasm -f elf64 $< -o $@

# -----------------------
# Build the kernel
# -----------------------

.PHONY: build-x86_64
build-x86_64: $(kernel_object_files) $(x86_64_object_files)
	mkdir -p dist/x86_64 && \
	x86_64-elf-ld -n -o dist/x86_64/kernel.bin -T targets/x86_64/linker.ld $(kernel_object_files) $(x86_64_object_files) && \
	cp dist/x86_64/kernel.bin targets/x86_64/iso/boot/kernel.bin && \
	grub-mkrescue /usr/lib/grub/i386-pc -o dist/x86_64/kernel.iso targets/x86_64/iso


.PHONY: clean
clean:
	rm -rf build dist targets/x86_64/iso/boot/kernel.bin
	find src/impl/kernel -name '*.o' -delete 2>/dev/null || true
	find src/impl/x86_64 -name '*.o' -delete 2>/dev/null || true
	echo "Clean complete."

.PHONY: debug
debug:
	@echo ""
	@echo "Kernel sources:"
	@echo "$(kernel_source_files)"
	@echo ""
	@echo "x86_64 sources:"
	@echo "$(x86_64_c_source_files)"
	@echo ""
	@echo "x86_64 objects:"
	@echo "$(x86_64_c_object_files)"
	@echo ""
