# Linux Device Driver Development

A beginner-friendly Linux Kernel Module project to understand the fundamentals of Linux device driver development using C.

## Overview

This project demonstrates how to:

- Create and compile a Linux Kernel Module.
- Understand kernel module initialization and cleanup.
- Register a custom entry in the `/proc` filesystem.
- Implement a read callback using `struct proc_ops`.
- Exchange information between kernel space and user space.
- View kernel messages using `dmesg`.

## Project Structure

```text
ldd/
├── ldd.c          # Linux kernel module source code
├── Makefile       # Kernel module build instructions
├── user-app.py    # User-space application
└── README.md      # Project documentation
```

## Technologies Used

- C
- Linux Kernel Modules
- Linux `/proc` filesystem
- Kernel APIs
- Make
- Ubuntu Linux

## Implementation Details

### 1. Kernel Module Initialization

The `module_init()` macro registers the module initialization function.

When the module is loaded using `insmod`, the initialization function is executed.

### 2. Kernel Module Cleanup

The `module_exit()` macro registers the cleanup function.

When the module is unloaded using `rmmod`, the cleanup function is executed.

### 3. Creating a `/proc` Entry

The `proc_create()` function creates a custom entry in the `/proc` filesystem.

This project uses the entry:

```text
/proc/my_ldd_driver
```

The entry is created with read-only permissions.

### 4. Read Callback

A read callback is registered through `struct proc_ops`.

When a user-space application reads the proc entry, the kernel invokes the registered callback.

The callback can transfer data from kernel space to user space using APIs such as `simple_read_from_buffer()`.

## Build Instructions

Clone the repository:

```bash
git clone https://github.com/YOUR_USERNAME/linux-device-drivers.git
cd linux-device-drivers
```

Compile the kernel module:

```bash
make
```

Clean generated build files:

```bash
make clean
```

## Load and Test the Module

Load the kernel module:

```bash
sudo insmod ldd.ko
```

Check whether the module is loaded:

```bash
lsmod | grep ldd
```

Check whether the proc entry exists:

```bash
ls -l /proc/my_ldd_driver
```

Read the proc entry:

```bash
cat /proc/my_ldd_driver
```

View kernel messages:

```bash
sudo dmesg | tail -20
```

## Unload the Module

Remove the kernel module:

```bash
sudo rmmod ldd
```

Verify that the module is unloaded:

```bash
lsmod | grep ldd
```

The `/proc/my_ldd_driver` entry should also be removed during module cleanup.


---
