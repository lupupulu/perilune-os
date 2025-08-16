CC = gcc -std=c99 -g -m64
MINGW = x86_64-w64-mingw32-gcc -std=c99 -O2 -g -m64
ASM = nasm -g
LD = ld
QEMU = qemu-system-x86_64 -cpu qemu64
TERMINAL = kitty

system/EFI/BOOT/BOOTX64.EFI: build/boot.efi build/kernel.elf
	-mkdir system/EFI
	-mkdir system/EFI/BOOT
	cp $< $@
	cp build/kernel.elf system


# kernrl
build/kernel.elf: build/kernel.o build/cpu.o build/memory.o
	$(LD) -nostdlib -static -T"kernel/link.ld" -o $@ $^

build/kernel.o: kernel/main.c
	$(CC) -Iboot -fno-stack-protector -fno-builtin -fno-PIC -nostdlib -c $< -o $@

build/cpu.o: kernel/cpu.asm
	$(ASM) -f elf64 $< -o $@

build/memory.o: kernel/memory.c
	$(CC) -Iboot -fno-stack-protector -fno-builtin -fno-PIC -nostdlib -c $< -o $@


# boot
build/boot.efi: boot/boot.c
	$(MINGW) -Iboot --static -e efi_main -nostdinc -nostdlib -fno-builtin -Wl,--subsystem,10 -o $@ $^

# build/boot.c: boot/boot.c build/ltag
# 	build/ltag $< $@

build/ltag: tools/ltag.c
	$(CC) $< -o $@





run-only:
	$(QEMU) -bios /usr/share/ovmf/x64/OVMF.4m.fd \
			-net none \
			-drive file=fat:rw:system,index=0,format=vvfat \
			-vga std \
			-m 4G \
			-serial stdio

run:
	@echo "Launch QEMU (localhost:1234)..."
	@$(TERMINAL) -T "QEMU" make qemu-run &
	@sleep 1
	@echo "Launch GDB and connect QEMU..."
	@$(TERMINAL) -T "GDB" make gdb-connect

qemu-run:
	$(QEMU) -bios /usr/share/ovmf/x64/OVMF.4m.fd \
			-net none \
			-drive file=fat:rw:system,index=0,format=vvfat \
			-vga std \
			-m 4G \
			-serial stdio \
			-s -S

gdb-connect:
	gdb -ex "target remote localhost:1234" \
	    -ex "symbol-file build/kernel.elf" \
	    -ex "break kmain" \
	    -ex "continue"

clean:
	-rm -rf build system
	-mkdir build
	-mkdir system