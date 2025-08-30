#!/usr/bin/env python3
import subprocess
import time

def run_qemu():
    cmd = [
        "qemu-system-x86_64",
        "-cdrom", "images/astraos.iso",
        "-m", "512M",
        "-nographic",
        "-serial", "mon:stdio"
    ]
    process = subprocess.Popen(cmd, stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True)
    time.sleep(5)  # Wait for boot
    output, _ = process.communicate(timeout=10)
    process.terminate()
    return "AstraOS Init Process" in output

if __name__ == "__main__":
    if run_qemu():
        print("Boot smoke test passed")
        exit(0)
    else:
        print("Boot smoke test failed")
        exit(1)
