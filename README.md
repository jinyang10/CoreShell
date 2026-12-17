# 🖥️ CoreShell — OS-Inspired Shell with Paging & Scheduling (C)

A custom command-line shell written in C that simulates core operating system concepts including **process scheduling, paging, memory management, and page replacement**.

---

## 🚀 Features

### 🧠 Command Interpreter

Supports the following commands:

* `help`
* `quit`
* `set VAR STRING`
* `print VAR`
* `run SCRIPT.TXT`
* `exec p1 [p2] [p3] POLICY`
* `my_ls`
* `echo STRING | $VAR`

---

### 🔁 Process Scheduling

Implements multiple scheduling algorithms:

* **FCFS (First Come First Serve)**
* **RR (Round Robin, quantum = 2)**
* **SJF (Shortest Job First)**
* **AGING** (simplified: re-sorts the queue by job length before each one-line slice; it has no wait counter)

---

### 📄 Paging System

* Programs are divided into **pages of 3 lines**
* Pages are loaded into a **frame store**
* Each process maintains a **page table**
* Supports:

  * Page faults
  * Page replacement (least recently used frame is evicted)
  * Lazy loading

---

### 💾 Memory Management

* **Frame Store** (simulated physical memory)
* **Variable Store** (key-value shell memory)
* Sizes set at compile time (`make mysh framesize=X varmemsize=Y`):

  * Example: `Frame Store Size = 21`, `Variable Store Size = 10`

---

### ⚠️ Page Fault Handling

When memory is full and a new page must be loaded:

```text
Page fault! Victim page contents:
<old page contents>
End of victim page contents.
```

---

### 📂 File System Interaction

* `my_ls` → lists files in current directory (via system call)
* Programs are copied into a simulated disk directory:

```text
BackingStore/
```

---

## 🧱 Project Structure

```text
CoreShell/
│
├── shell.c            # Main shell loop
├── interpreter.c      # Command parsing & execution
├── kernel.c           # Scheduler + paging logic
├── pcb.c              # Process Control Block
├── cpu.c              # CPU simulation
├── shellmemory.c      # Memory (frames + variables)
│
├── *.h                # Header files
├── Makefile           # Build config
│
├── testcases_public/  # Test programs (prog1 ... prog12) and cases (tc1 ... tc5)
└── BackingStore/      # Simulated disk (runtime)
```

---

## ⚙️ Build & Run

### 🔧 Compile

```bash
make mysh framesize=18 varmemsize=10
```

Both sizes are in lines. The frame store holds 3 lines per frame.

### ▶️ Run shell

```bash
./mysh
```

---

## 🧪 Testing

### Run test cases

The test files are in `testcases_public/`. Each test case expects a frame store size (the first line of its `_result` file):

```bash
make mysh framesize=18 varmemsize=10 && (cd testcases_public && ../mysh < tc1)   # tc1, tc2, tc4 use 18
make mysh framesize=21 varmemsize=10 && (cd testcases_public && ../mysh < tc3)
make mysh framesize=6 varmemsize=10 && (cd testcases_public && ../mysh < tc5)
```

### Compare output

```bash
cd testcases_public
../mysh < tc3 > output.txt
diff -bB output.txt tc3_result   # ignore trailing whitespace
```

### Example: round robin with one page eviction

Output of `tc3` with a 21-line frame store (7 frames of 3 lines):

```text
$ cat tc3
exec prog7 prog8 prog9 RR
$ ../mysh < tc3
Frame Store Size = 21; Variable Store Size = 10
P7L1
P7L2
P8L1
P8L2
P9L1
P9L2
P7L3
P7L4
P8L3
P8L4
P9L3
P9L4
P7L5
P7L6
P8L5
P8L6
P9L5
P9L6
Page fault! Victim page contents:
echo P7L1
echo P7L2
echo P7L3
End of victim page contents.
P7L7
P8L7
P8L8
```

---

## 🧠 Key Concepts Demonstrated

* Virtual Memory (paging, page tables)
* Page Replacement (LRU)
* CPU Scheduling algorithms
* Process lifecycle management (PCB)
* Memory abstraction & simulation
* System-level programming in C

---

## ⚠️ Notes

* Designed for educational purposes (Operating Systems simulation)
* Behavior depends on environment (requires Unix-like commands for `cp`, `rm`, `ls`)
* Works best in **MSYS2 / Git Bash / Linux**

---

## 🛠️ Future Improvements

* More realistic AGING implementation
* Other page replacement strategies (FIFO, clock)
* Dynamic memory resizing
* Cross-platform filesystem support
* Better error handling

---

## 👤 Author

**Jin Yang**
Computer Engineering @ York University

---

## 📜 License

This project is for educational use.
