# xv6 Memory Protection

An extension of MIT's RISC-V xv6 teaching kernel that relocates user stacks and grows them on demand. The work touches process creation, page permissions, heap limits, and the user-mode trap path.

## Virtual address space

```text
High addresses
  Trampoline and trapframe
  Reserved space
  User stack (grows down)
  Guard page (user access disabled)
  Free address space
  Heap (grows up)
  ELF segments
  Low pages with user access disabled, including address zero
Low addresses
```

- **Program loading.** The standard user linker script starts at `0x2000`. The loader allocates pages with permissions derived from the ELF segments and removes user access from the first two pages. During `exec`, it installs an initial stack and user-inaccessible guard near the top of user virtual memory and copies arguments onto the new stack.
- **Stack growth.** On a user load or store page fault, the trap path allows growth within two pages below the recorded stack bottom if there is room above the heap. It allocates the required pages, clears user access on the new guard, makes the old guard user-accessible, and updates the stack bottom. The trap handler also retains xv6's lazy heap fault path.
- **Process lifecycle.** `fork` copies the relocated stack and guard separately from the low address range. Teardown frees both ranges. Kernel argument reads recognize the relocated stack, and eager and lazy heap growth respect the high stack region.

The coursework changes are concentrated in [exec.c](kernel/exec.c), [trap.c](kernel/trap.c), [proc.c](kernel/proc.c), and [vm.c](kernel/vm.c), with supporting changes to syscall boundaries, user linking, and tests. The growth rule uses fault proximity to the recorded boundary. The guard moves as the stack grows.

## Build and run

Use Linux with GNU Make, a host C compiler, a GCC/binutils RISC-V cross toolchain, QEMU for `riscv64` (7.2 or newer), Perl, and `bc`. Install Python 3 to run the test harness. On Debian, the relevant packages include `build-essential gcc-riscv64-linux-gnu qemu-system-riscv perl bc python3`.

```sh
make kernel/kernel fs.img
make qemu
```

At the xv6 prompt, enter `stackgrow 20` to exercise recursive stack growth. Run `memtest` to print stack and heap addresses and attempt a null read. The read traps and terminates the process before the following write. To exit QEMU, press Ctrl+A, then X.

## Testing and validation

```sh
python3 test-xv6.py -q usertests
```

The archive adapts the lazy heap boundary test to the relocated stack and disables the baseline `stacktest` entry. The [coursework disclosure](AI_Usage_Statement.md) records earlier lab runs with recursion depths of 6, 20, and 40.

On Debian Linux with RISC-V GCC 14 and QEMU 10.0.13, the kernel and filesystem built, the quick suite passed, recursion completed at all three depths, and the null read raised a user fault. The log and orphan recovery checks passed on a rerun of `python3 test-xv6.py crash` with `procps` installed. The first run stopped in the harness after a missing output match.

The full suite also reported `ALL TESTS PASSED` on a longer run after an initial 260-second cutoff during the slow tests. Run `python3 test-xv6.py usertests` to include the slow cases.

The standalone `forktest` program faults at startup. Its legacy link rule places its entry point within the protected low pages.

## Coursework and attribution

Completed at William & Mary on a course-provided xv6 branch. The upstream operating system belongs to its original contributors. See the original [README](README) and [xv6 license](LICENSE) for acknowledgments and terms. The coursework changes implement the memory layout and protection changes described above. ChatGPT provided implementation guidance and debugging assistance, documented in the [original AI usage statement](AI_Usage_Statement.md).
