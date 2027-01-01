# Linux `procfs` Kernel Module & VFS Visualizer — `/proc/My_LKM_in_Linux` 

A hands-on Linux kernel module (`proc_ldd.ko`), Python user-space test scripts, and a zero-dependency interactive HTML visualizer showing how user-space `open()`, `readline()`, and `write()` calls traverse the Linux VFS and kernel memory.

## What's Inside
- **Kernel Module (`kernel/proc_ldd.c`):** Registers `/proc/My_LKM_in_Linux` (`0666`) using `proc_ops` with `proc_ldd_open`, `proc_ldd_read`, and `proc_ldd_write` backed by a `kBuff` buffer.
- **Python Clients (`user/read_proc.py`, `user/write_proc.py`):** User-space scripts for reading a line via `readline()` and sending messages via `input()` + `with open(..., "w")`.
- **Interactive Visualizer (`docs/index.html`):** Clickable code lines, animated User/Kernel boundary transitions, `dmesg` log sync, expandable `struct file` / `struct inode` / `struct proc_inode` inspectors (Type, Member, Role), 4 themes, and a side-by-side comparison against a normal SSD-backed file.

## Build & Test
```bash
sudo dmesg -c
cd kernel
make
ls
sudo insmod proc_ldd.ko
ls -l /proc/Shashudon_in_Linux
sudo dmesg -w (this terminal will show the kernel buffer log)

->open two new terminals
In terminal 1 : python3 ../user/read_proc.py
In terminal 2 : python3 ../user/write_proc.py

sudo rmmod shashudon
make clean
