CC = gcc -std=c99 -g -m64 -O2
MINGW = x86_64-w64-mingw32-gcc -std=c99 -O2 -g -m64 -DPRINT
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
build/kernel.elf: build/kernel.o build/cpu.o build/memory.o build/device.o build/print.o
	$(LD) -nostdlib -static -T"kernel/link.ld" -o $@ $^

build/kernel.o: kernel/main.c
	$(CC) -Iboot -fno-stack-protector -fno-builtin -fno-PIC -nostdlib -c $< -o $@

build/cpu.o: kernel/cpu.asm
	$(ASM) -f elf64 $< -o $@

build/memory.o: kernel/memory.c
	$(CC) -Iboot -fno-stack-protector -fno-builtin -fno-PIC -nostdlib -c $< -o $@

build/device.o: kernel/device.c
	$(CC) -Iboot -fno-stack-protector -fno-builtin -fno-PIC -nostdlib -c $< -o $@

build/print.o: kernel/print.c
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
			-machine q35 \
			-m 4G \
			-serial stdio


perilune.qcow2: system/EFI/BOOT/BOOTX64.EFI
	dd if=/dev/zero of=perilune.img bs=1M count=256
	mkfs.fat -F 32 perilune.img
	mmd -i perilune.img ::/EFI
	mmd -i perilune.img ::/EFI/BOOT
	mcopy -i perilune.img system/EFI/BOOT/BOOTX64.EFI ::/EFI/BOOT/
	mcopy -i perilune.img build/kernel.elf ::
	qemu-img convert -f raw -O qcow2 perilune.img perilune.qcow2
run-img: perilune.qcow2
	$(QEMU) -bios /usr/share/ovmf/x64/OVMF.4m.fd \
			-net none \
			-drive file=perilune.qcow2,if=none,id=boot_drive,format=qcow2 \
			-device ide-hd,drive=boot_drive,bus=ide.0 \
			-cpu qemu64 \
			-machine q35 \
			-m 4G \
			-serial stdio

run: system/EFI/BOOT/BOOTX64.EFI
	@echo "Launch QEMU (localhost:1234)..."
	@$(TERMINAL) -T "QEMU" make qemu-run &
	@sleep 1
	@echo "Launch GDB and connect QEMU..."
	@$(TERMINAL) -T "GDB" make gdb-connect

qemu-run:
	$(QEMU) -bios /usr/share/ovmf/x64/OVMF.4m.fd \
			-net none \
			-drive file=fat:rw:system,index=0,format=vvfat \
			-machine q35 \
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
	-rm perilune.iso perilune.qcow2 perilune.img