# xv6 Operating System — Kernel & System Programming Extensions

This repository contains my systems programming coursework and kernel-level extensions built on top of the **MIT xv6** Unix-like teaching operating system. The project focuses on understanding OS internals—including process lifecycle management, inter-process communication (IPC), custom system calls, file descriptors, and user-level multithreading—through hands-on C implementation.

## Core Objectives

* **Kernel & User-Space Interaction:** Implementing custom system calls to expose kernel-level process metrics and state transitions to user space.
* **Process & Concurrency Control:** Building multi-process hierarchies, signal-based termination mechanisms, and synchronized user-level threads.
* **Low-Level I/O & IPC:** Managing file descriptors, standard I/O redirection, and pipe-based communication without high-level standard library abstractions.

---

## Implemented Modules & Extensions

### 1. Process Management & IPC
* **`pingpong`:** Implements bidirectional single-byte inter-process communication between a parent and child process using two anonymous `pipe` pairs and process synchronization via `wait`.
* **`proctree`:** Dynamically generates a multi-level process hierarchy based on specified depth and child count parameters using `fork`, printing the indented tree structure.
* **`orphan`:** Demonstrates orphan process behavior by terminating the parent process early and verifying automatic reparenting to the `init` process (PID 1).

### 2. Custom System Calls & Process Inspection
* **`getppid`:** Added a custom system call to retrieve the Parent Process ID (`PPID`) directly from the kernel's process table (`proc` struct).
* **`waitpid`:** Extended process synchronization to allow a parent process to block until a specific target PID terminates, rather than waiting for any arbitrary child.
* **`ps`:** Implemented a user-space process status utility querying kernel process structures to display active `PID`, `PPID`, execution state, and process names with filtering support.
* **`kill2`:** Implemented targeted process termination by setting `p->killed = 1` in the kernel process table and waking sleeping processes so they can exit cleanly.

### 3. Kernel State Transition Logging
* **`states` (`proclog`):** Instrumented the kernel scheduler and process state machine with a 32-element circular ring buffer (`proclog`) to record and inspect real-time process state transitions (e.g., `RUNNABLE`, `RUNNING`, `SLEEPING`, `ZOMBIE`).

### 4. File System Operations & I/O Redirection
* **`cp`:** Built a low-level file copy utility utilizing buffered I/O (512-byte chunks) and raw system calls (`open` with `O_RDONLY`, `O_CREATE | O_WRONLY | O_TRUNC`, `read`, `write`, `close`).
* **`redir`:** Demonstrates file descriptor manipulation by closing `stdout` (`fd 1`), opening a target output file so it occupies `fd 1`, and replacing the process image via `exec` (`cat`).
* **`readtest`:** Added the `getreadcount()` system call to track cumulative `read()` invocations across the kernel, verified by reading 100 bytes from `README` before and after execution.

### 5. User-Level Multithreading (`uthread`)
* **`prodcons`:** Implemented a classic Producer-Consumer concurrency model using cooperative user-level threads (`uthread`) with isolated execution stacks, managing synchronized access to a 4-slot bounded buffer for items `1–10` and clean `thread_exit` teardown.

---

## Build & Run

Ensure you have the RISC-V / x86 cross-compiler toolchain and **QEMU** installed on your Linux environment (or WSL):

```bash
# Compile the kernel and user-space programs
make

# Boot xv6 inside QEMU (no graphical window)
make qemu-nox
```

Once inside the xv6 shell, you can run any of the implemented utilities directly (e.g., `ps`, `proctree 2 2`, `pingpong`, `prodcons`, `readtest`).
