# Kernel Module

## Intro

The kernel module's source code is in `sys_enter_probe.c`.
You can build the module using `make module`.
You can load the module using `sudo insmod sys_enter_probe.ko`
As soon as you load the kernel module it becomes and extension of the kernel as long as it is loaded.
You can unload the module using `sudo rmmod sys_enter_probe`.

This kernel module extends the kernel by registering the `probe` function to the syscall entry path.
This means that the `probe` function runs every time any process in the system issues a syscall.
The `regs` argument holds the value of the registers and the `id` argument holds the syscall number.
The `data` argument will be `NULL` in our case.

The `pr_*` kernel functions used in the module such as `pr_info` and `pr_error` print to kernel's ring buffer which you can print to your terminal using `sudo dmesg`.
You might find it helpful to first clear the buffer using `sudo dmesg -C`.

## Objective

The victim user-space program is in `victim.c`. You can build this program using `make victim`.
We want our kernel module to change all write syscalls to fd number 3 in the victim process to a read syscall.

Start be reading `victim.c` and `victim_file.txt`.
What would the output be with a normal write syscall?
What would the output be with if you change the write to fd 3 to a read?
After answering the question above you can use `./victim` to test your kernel module.

## Hints

Here are some hints:

* Inside your kernel module you have access to the `current` variable which is of type `struct task_stuct *` and point to the `task_struct` (PCB) of the current process.
* You might find the member `comm` in this struct useful. Checkout this [link](https://elixir.bootlin.com/linux/v7.3.4/source/include/linux/sched.h#L1190).
* Checkout this [link](https://elixir.bootlin.com/linux/v7.3.4/source/lib/string.c#L260) for string comparison.
* In x86_64, `rax` holds the syscall number and `rdi` holds the first argument.
Checkout this [link](https://elixir.bootlin.com/linux/v7.3.4/source/arch/x86/include/asm/ptrace.h#L103) for the layout of `pt_regs`.
* Feel free to call TAs and ask questions.

