[![C](https://img.shields.io/badge/language-C-00599C)](https://en.wikipedia.org/wiki/C_(programming_language))
[![x86 Assembly](https://img.shields.io/badge/language-x86%20Assembly-7A4E24)](https://en.wikipedia.org/wiki/X86_assembly_language)
[![Build](https://img.shields.io/badge/build-GNU%20toolchain%20required-blue)](#building-and-execution)
[![License](https://img.shields.io/badge/license-not%20set-lightgrey)](#license)

# Demand Paging Engine for XINU

Demand Paging Engine for XINU is a virtual memory subsystem for the 32-bit XINU kernel. It adds demand-paged mappings, process-private virtual heaps, an x86 page fault handler, software-emulated backing stores, and Second-Chance frame eviction.

## Architecture & Core Systems

### 1. Virtual Memory Mapping

The subsystem introduces `xmmap()` and `xmunmap()` for mapping virtual page ranges onto backing-store regions. These calls allow a process to create explicit virtual memory windows backed by swap-like storage without touching the kernel heap.

Private virtual heaps are provisioned through `vcreate()`. A process created with `vcreate()` receives its own heap in virtual address space, and `vgetmem()` / `vfreemem()` allocate and free blocks from that heap. This keeps per-process heap growth isolated from the global allocator.

### 2. Backing Store Emulation

The kernel has no filesystem and no block device layer for swap, so backing storage is emulated with physical memory. Frames 2048 through 4095, covering physical addresses `0x00800000` through `0x00FFFFFF`, are reserved as eight fixed backing stores.

Each backing store spans 1 MiB and holds up to 256 pages at 4 KiB per page. `read_bs()` and `write_bs()` treat those reserved regions as page-addressable storage and copy pages between resident frames and the emulated store.

### 3. Page Fault ISR & Data Structures

x86 page faults arrive on interrupt vector 14. The low-level stub in `paging/pfintr.S` captures the fault context and transfers control to `pfint()`, which reads CR2 to recover the faulting virtual address.

The handler walks the current process page directory and page tables, allocates page tables on demand, and installs leaf mappings for faulting pages. When a page is not resident, the handler resolves the corresponding backing-store slot and reads the page into a newly allocated frame.

Paging metadata is centered on:

- `pd_t` and `pt_t` in `h/paging.h` for x86 page directory and page table entries.
- `bsm_tab[]` for backing-store ownership, virtual page ranges, and private-heap reservations.
- `frm_tab[]` for the inverted page table. Each frame records status, owning process, virtual page number, reference count, dirtiness, and replacement-list links.

The inverted page table allows the kernel to move from a victim frame back to its owning virtual mapping without scanning every process page table.

### 4. Eviction Policy

Resident page frames are tracked in a circular list and evicted with the Second-Chance (`SC`) policy. The replacement pass inspects the accessed bit in the owning page table entry. A recently accessed page gets its bit cleared and stays in the rotation; the first unaccessed page frame becomes the victim.

If the victim page is dirty, it is written back to the emulated backing store before the mapping is invalidated. The owning page table reference counts are updated so empty page tables can be torn down when their last resident page disappears.

## Repository Layout

- `paging/`: backing-store management, page fault handling, replacement policy, and virtual heap support
- `sys/`: kernel initialization, process lifecycle integration, and core XINU runtime
- `h/paging.h`: paging data structures, constants, and external interfaces
- `compile/`: build system and QEMU launch targets
- `misc/`: standalone paging test program and reference output

## Building and Execution

Prerequisites:

- GNU Make
- GCC with 32-bit code generation support
- GNU binutils for `as` and `ld`
- `qemu-system-i386`

Build the kernel image:

```sh
cd compile
make clean all
```

Run it under QEMU:

```sh
cd compile
make run
```

Start QEMU halted with a GDB stub:

```sh
cd compile
make debug
```

The build produces `compile/xinu.elf`. The run targets use QEMU's `-nographic` mode and boot that ELF image directly.

## License

This repository currently preserves upstream notice blocks from the original XINU codebase and related components. No repository-wide replacement license is declared here.
