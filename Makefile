CC = gcc -std=c99 -m64
CFLAG = -Iboot -fno-stack-protector -fno-builtin -fno-PIC -nostdlib
MINGW = x86_64-w64-mingw32-gcc -std=c99 -O2 -m64
ASM = nasm
LD = ld
QEMU = qemu-system-x86_64 -cpu qemu64
TERMINAL = kitty

DEBUG ?= 1
OPTIMIZE ?= 1

ifeq ($(DEBUG),1)
	CC += -g
	ASM += -g
	MINGW += -DPRINT
endif

ifeq ($(OPTIMIZE),1)
	CC += -O2
endif

system/EFI/BOOT/BOOTX64.EFI: build/boot.efi build/kernel.elf
	-mkdir system/EFI
	-mkdir system/EFI/BOOT
	cp $< $@
	cp build/kernel.elf system


# kernrl
build/kernel.elf: build/kernel.o build/cpu_asm.o build/cpu_c.o build/memory.o build/device.o build/print.o
	$(LD) -nostdlib -static -T"kernel/link.ld" -o $@ $^

build/kernel.o: kernel/main.c
	$(CC) $(CFLAG) -c $< -o $@

build/cpu_asm.o: kernel/cpu.asm build/ap_trampoline_offsets.h
	$(ASM) -f elf64 $< -o $@

build/cpu_c.o: kernel/cpu.c
	$(CC) $(CFLAG) -c $< -o $@

build/memory.o: kernel/memory.c
	$(CC) $(CFLAG) -c $< -o $@

build/device.o: kernel/device.c build/ap_trampoline.h
	$(CC) $(CFLAG) -I. -c $< -o $@

build/ap_trampoline.h: build/ap_trampoline.bin build/bin2h
	echo "#ifndef _AP_TRAMPOLINE_H_" > build/ap_trampoline.h
	echo "#define _AP_TRAMPOLINE_H_" >> build/ap_trampoline.h
	build/bin2h build/ap_trampoline.bin build/ap_trampoline.h ap_trampoline_bin
	echo "unsigned long ap_trampoline_size=sizeof(ap_trampoline_bin);" >> build/ap_trampoline.h
	echo "#endif" >> build/ap_trampoline.h

build/ap_trampoline_offsets.h: kernel/ap_trampoline.asm
	nasm -f elf64 -o build/ap_trampoline.o kernel/ap_trampoline.asm
	nm build/ap_trampoline.o | grep -E "(cpu_count_addr|cpu_core_addr|ap_started_addr|ap_stack_top|gdt_descriptor|idt_ptr)" | awk '{print "%define " $$3 "_OFFSET 0x" $$1}' > $@

build/ap_trampoline.bin: kernel/ap_trampoline.asm
	$(ASM) -f bin $< -o $@

build/print.o: kernel/print.c
	$(CC) $(CFLAG) -c $< -o $@


# boot
build/boot.efi: boot/boot.c
	$(MINGW) -Iboot --static -e efi_main -nostdinc -nostdlib -fno-builtin -Wl,--subsystem,10 -o $@ $^

# build/boot.c: boot/boot.c build/ltag
# 	build/ltag $< $@

#tools
build/ltag: tools/ltag.c
	$(CC) $< -o $@

build/bin2h: tools/bin2h.c
	$(CC) $< -o $@



run-only: system/EFI/BOOT/BOOTX64.EFI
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
			-smp 4,cores=2,threads=2,sockets=1\
			-s -S

gdb-connect:
	gdb -ex "target remote localhost:1234" \
	    -ex "symbol-file build/kernel.elf" \
	    -ex "break kmain" \
	    -ex "continue"

clean:
	-rm -rf build system
	-mkdir build
	-echo "#ifndef _AP_TRAMPOLINE_H_" > build/ap_trampoline.h
	-echo "#define _AP_TRAMPOLINE_H_" >> build/ap_trampoline.h
	-echo "unsigned char ap_trampoline_bin[]={};" >> build/ap_trampoline.h
	-echo "unsigned long ap_trampoline_size=sizeof(ap_trampoline_bin);" >> build/ap_trampoline.h
	-echo "#endif" >> build/ap_trampoline.h
	-mkdir system
	-rm perilune.qcow2 perilune.img