# XV6 Enhancement Report

* Overview
This project improves the xv6 OS by adding a system call to track bytes read and implementing new scheduling algorithms: FCFS and CFS.

---

* Part A: getreadcount System Call

- * What was added?
  A new system call, `getreadcount`, returns the total number of bytes read by all processes since boot.
 
  - A global counter tracks bytes read in `sys_read()`.
  - Access to the counter is protected by a spinlock.
  - The user program `readcount.c` demonstrates the feature by reading a file and showing the counter increase.

---

* Part B: Scheduling Algorithms

  1. FCFS (First Come First Serve)
- **Logic: Schedules the process with the earliest creation time.

- **Implementation:
  - Added `ctime` to the process struct.
  - Scheduler picks the oldest runnable process.
  - Non-preemptive: runs until completion or yield.

  2. CFS (Completely Fair Scheduler)
- **Logic: Schedules the process with the lowest virtual runtime (vRuntime).
- * Implementation:
  - Each process has a `nice` value and a calculated weight.
  - vRuntime tracks normalized CPU usage.
  - Time slices are dynamic: `48 / runnable processes`, minimum 3 ticks.
  - Scheduler logs vRuntime and scheduling decisions for transparency.

 3. Compilation
- Select scheduler at build time:
  ```bash
  make clean && make SCHEDULER=FCFS   #  for FCFS
  make clean && make SCHEDULER=CFS    # for CFS
  make clean && make                  # Round Robin is the default one
  

---

^^^ Testing & Verification

- * Test programs: 
  - `readcount.c` for system call
  - `schedulertest.c` for scheduler behavior
- * Debugging:
  - Use `Ctrl+P` for process info (`procdump`)
  - CFS logs show vRuntime and chosen process
- * Performance: 
  - Compared average waiting, turnaround, and response times across schedulers using `schedulertest` on one CPU.

---

** Key Challenges & Solutions

- **Format strings:** Cast `uint64` to `int` for printing.
- **Concurrency:** Used spinlocks for safe counter updates.
- **Scheduler selection:** Preprocessor macros for clean code separation.

---

*** File Structure

```
xv6-riscv/
├── kernel/      # Core OS code and schedulers
├── user/        # User programs and system call stubs
└── Makefile     # Scheduler selection support
```

---

** Conclusion

- The new system call and schedulers work as intended.
- The code is modular and easy to extend.
- Testing confirms correct behavior and fair scheduling.

---

** Future Work

- Add MLFQ scheduler
- Allow dynamic nice value changes
- Collect more detailed scheduler