.PHONY: all kernel apps clean run iso

all: kernel apps

kernel:
	./tools/build_kernel.sh

apps:
	$(MAKE) -C user/apps

iso: kernel
	rm -rf /tmp/cit211-iso
	mkdir -p /tmp/cit211-iso/boot/grub
	cp build/kernel.elf /tmp/cit211-iso/boot/kernel.elf
	cp boot/grub/grub.cfg /tmp/cit211-iso/boot/grub/grub.cfg
	grub-mkrescue -o build/star-os.iso /tmp/cit211-iso

run: iso
	qemu-system-x86_64 -display sdl -cdrom build/star-os.iso

clean:
	rm -rf build/*.o build/kernel.elf
	$(MAKE) -C user/apps clean
