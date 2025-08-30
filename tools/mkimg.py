#!/usr/bin/env python3
import os
import subprocess
import argparse

def create_image(arch, install_dir, output):
    kernel = os.path.join(install_dir, "kernel.elf")
    initrd = os.path.join(install_dir, "initrd.img")
    grub_cfg = os.path.join("boot", "grub", "grub.cfg")

    # Create initrd
    subprocess.run(["tar", "-cf", initrd, "-C", install_dir, "bin"])

    # Create ISO
    os.makedirs("build/iso/boot", exist_ok=True)
    subprocess.run(["cp", kernel, "build/iso/boot/kernel.elf"])
    subprocess.run(["cp", initrd, "build/iso/boot/initrd.img"])
    subprocess.run(["cp", grub_cfg, "build/iso/boot/grub/grub.cfg"])
    subprocess.run([
        "grub-mkrescue",
        "-o", output,
        "build/iso"
    ])

if __name__ == "__main__":
    parser = argparse.ArgumentParser(description="Create AstraOS bootable image")
    parser.add_argument("arch", choices=["x86_64", "riscv64"], help="Target architecture")
    parser.add_argument("install_dir", help="Install directory")
    parser.add_argument("output", help="Output ISO file")
    args = parser.parse_args()
    create_image(args.arch, args.install_dir, args.output)