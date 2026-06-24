# 🖥️ SulemanShell — Custom Unix Command Line Shell

A fully functional Unix-like shell built from scratch in **C++17** as part of my **Operating Systems** coursework at Air University. SulemanShell goes beyond basic command execution — it includes a complete suite of **live OS concept demonstrations** covering processes, IPC, synchronization, and deadlocks.

---

## ✨ Features

### 🔧 Core Shell Features
- Custom prompt: `SulemanShell>`
- Execute any standard Linux command (`ls`, `pwd`, `cat`, etc.)
- **Piping** — chain commands with `|`
- **Background execution** — run commands with `&`
- **Job control** — `jobs`, `fg`, `bg`
- **Environment variables** — `export VAR=value` + `$VAR` expansion
- **Command history** — view all past commands with `history`
- **Signal handling** — graceful `Ctrl+C` (SIGINT) and `Ctrl+Z` (SIGTSTP) handling
- Built-in `help`, `cd`, `clear`, `exit`

### 🎓 Live OS Concept Demonstrations
Type any command below inside the shell to see the concept in action:

| Command | Concept Demonstrated |
|---|---|
| `zombie` | Zombie process creation |
| `orphan` | Orphan process demonstration |
| `schedule` | CPU scheduling simulation |
| `demo_pipe` | Pipe-based IPC |
| `demo_shm` | Shared Memory IPC |
| `demo_msgq` | Message Queue IPC |
| `demo_sem` | Semaphore synchronization |
| `demo_threads` | POSIX multithreading |
| `demo_race` | Race condition (unsafe) |
| `demo_mutex` | Mutex fix for race condition |
| `demo_deadlock` | Deadlock simulation (Ctrl+C to exit) |
| `demo_nodead` | Deadlock prevention strategy |
| `demo_rw` | Reader-Writer problem |

---

## 🛠️ Tech Stack

| Technology | Usage |
|---|---|
| C++17 | Core shell logic |
| POSIX APIs | `fork()`, `exec()`, `waitpid()`, `pipe()` |
| POSIX Threads (`pthreads`) | Multithreading demos |
| System V IPC | Shared memory, message queues, semaphores |
| Makefile | Build automation |

---

## 📂 Project Structure

```
SulemanShell/
│
├── main.cpp        # Entry point — initializes and runs the shell
├── shell.cpp/.h    # Core shell: input loop, parsing, dispatch
├── process.cpp/.h  # Process management: fork/exec, zombie, orphan
├── jobs.cpp/.h     # Job control: background jobs, fg/bg, scheduling
├── ipc.cpp/.h      # IPC demos: pipe, shared memory, message queue, semaphore
├── sync.cpp/.h     # Sync demos: threads, race condition, mutex, deadlock, R-W
└── Makefile        # Build configuration
```

---

## ▶️ Build & Run

**Requirements:** Linux/macOS, g++ with C++17 support

```bash
# Clone the repo
git clone https://github.com/Sulemansaqib243342/Mini_Command_Line_Shell.git
cd Mini_Command_Line_Shell

# Build
make

# Run
./SulemanShell
```

**Clean build:**
```bash
make clean && make
```

---

## 🎮 Example Usage

```bash
========================================
   Welcome to SulemanShell - OS Project
   Air University, Islamabad
========================================

SulemanShell> ls | grep .cpp
SulemanShell> export NAME=Suleman
SulemanShell> echo $NAME
Suleman
SulemanShell> sleep 10 &
[1] Job added: sleep
SulemanShell> jobs
[1] RUNNING  sleep
SulemanShell> demo_mutex
# Live mutex vs race condition comparison
SulemanShell> demo_deadlock
# Deadlock simulation — press Ctrl+C to break
SulemanShell> exit
Goodbye! Exiting SulemanShell.
```

---

## 💡 OS Concepts Implemented

- Process creation and management (`fork`, `exec`, `wait`)
- Signal handling (`SIGINT`, `SIGTSTP`, `SIGCHLD`)
- Pipe-based inter-process communication
- Shared memory and message queues (System V IPC)
- POSIX threads and mutex synchronization
- Deadlock simulation and prevention (resource ordering)
- Reader-Writer problem with semaphores
- CPU scheduling demonstration

---

## 👨‍💻 Author

**Suleman Saqib**
BS Information Technology — Air University, Islamabad
[LinkedIn](https://www.linkedin.com/in/sulemansaqib/) • [GitHub](https://github.com/Sulemansaqib243342)
