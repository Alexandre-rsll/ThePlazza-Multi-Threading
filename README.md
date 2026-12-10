# The Plazza

A pizzeria simulation in C++20 that runs each kitchen as a separate process and each cook as a thread. It is a hands-on exercise in process creation, thread pools, synchronization and inter-process communication on Linux.

![C++20](https://img.shields.io/badge/C%2B%2B-20-00599C)
![Platform](https://img.shields.io/badge/platform-Linux%20%2F%20POSIX-lightgrey)
![Build](https://img.shields.io/badge/build-Make-informational)

## The problem

A restaurant takes orders faster than one kitchen can cook them. The reception has to spread the work across kitchens, open a new one when all are full, and close the ones that stay idle. Each kitchen has a limited stock of ingredients that refills over time, and several cooks who share it.

In code, that means: a parent process that forks children on demand, a pool of worker threads in each child, shared state protected by mutexes and condition variables, and a message protocol over pipes between the processes.

## Features

- **Interactive shell**: orders like `regina XXL x2; fantasia M x1`, plus `status` and `exit`.
- **Strict order parser**: case-insensitive pizza type, exact size (`S`, `M`, `L`, `XL`, `XXL`), count `xN` with N >= 1, several orders per line separated by `;`.
- **One process per kitchen**: kitchens are created with `fork()` when every open kitchen is full.
- **Load balancing**: each pizza goes to the running kitchen with the fewest pending pizzas.
- **Thread pool per kitchen**: N cook threads and a bounded queue of 2N pizzas.
- **Shared ingredient stock**: 9 ingredients, 5 units each at start, +1 unit of each on every restock tick, handled by a dedicated thread.
- **IPC over pipes**: a bidirectional `Channel` built from two pipes, with length-prefixed binary messages.
- **Automatic shutdown**: a kitchen with no work for 5 seconds exits by itself, and the reception removes it.
- **Refusal and redispatch**: a kitchen that cannot queue a pizza sends it back, and the reception assigns it elsewhere.

## Architecture

```mermaid
flowchart LR
    U[stdin] --> R[Reception: main thread]
    R --> P[Parser]
    P --> D[Dispatcher: least loaded kitchen]
    D -->|fork when all full| K1
    D -->|Order message| K1[Kitchen process 1]
    D -->|Order message| K2[Kitchen process N]
    subgraph Kitchen process
        K1 --> TP[Thread pool: N cooks]
        TP --> I[Ingredients + restock thread]
    end
    K1 -->|OrderComplete / Refuse| L[Reception listener thread]
    K2 -->|OrderComplete / Refuse| L
    L --> D
```

The reception runs two threads. The main thread reads stdin, parses orders and dispatches them. A listener thread waits on every kitchen pipe with `select()`, prints finished pizzas, redispatches refused ones and drops kitchens that have exited. Both share the kitchen list under one mutex.

Each kitchen process reads its pipe with a 100 ms timeout, pushes orders into its thread pool, and closes after 5 seconds without activity. A cook waits until the stock holds every ingredient of its pizza, takes them atomically, then sleeps for the cooking time (base time multiplied by the first argument).

| Pizza | Ingredients | Base time |
|---|---|---|
| Margarita | dough, tomato, gruyere | 1 s |
| Regina | dough, tomato, gruyere, ham, mushrooms | 2 s |
| Americana | dough, tomato, gruyere, steak | 2 s |
| Fantasia | dough, tomato, eggplant, goat cheese, chief love | 4 s |

**Technical choices**

- **Thin wrappers over the standard library.** `Mutex`, `ScopedLock`, `ConditionVariable`, `Thread` and `Process` encapsulate the primitives in RAII classes: a `Thread` joins on destruction, a `Channel` closes its file descriptors.
- **Pipes, not sockets or shared memory.** Each kitchen gets two anonymous pipes created before `fork()`. The child closes every file descriptor it inherited from the other kitchens, so one kitchen cannot block or read another's channel.
- **Stream operators for messages.** `channel << msg` and `channel >> msg` send a 4-byte size followed by the packed message, which keeps the IPC code readable at the call site.
- **Atomic ingredient check.** A cook checks and consumes all its ingredients under the same lock, so two cooks never split a stock that only covers one pizza.
- **Bounded queue.** The pool refuses work beyond 2 pizzas per cook, which is the signal the reception uses to open a new kitchen.

## Tech stack

| Component | Technology | Role |
|---|---|---|
| Language | C++20, g++ | Whole program |
| Build | Make | `plazza` binary |
| Processes | `fork`, `kill`, `waitpid`, `SIGCHLD` | One process per kitchen |
| Threads | `std::thread`, `std::mutex`, `std::condition_variable_any`, atomics | Cooks, restock, listener |
| IPC | `pipe`, `read`, `write`, `select` | Messages between reception and kitchens |

## Installation

Requirements: Linux (or WSL), `g++` with C++20 support, `make`. The code uses POSIX headers (`sys/wait.h`, `sys/select.h`, `unistd.h`) and does not compile with a native Windows toolchain.

```bash
git clone <repo-url> plazza && cd plazza
make            # builds ./plazza
```

Other targets: `make re` (rebuild), `make clean` and `make fclean` (both remove the binary).

## Usage

### Quick start

```bash
./plazza 0.5 2 1000
```

| Argument | Type | Meaning |
|---|---|---|
| `multiplier` | float > 0 | Multiplies every cooking time (0.5 = twice as fast) |
| `cooks_per_kitchen` | int > 0 | Cook threads in each kitchen |
| `restock_ms` | int > 0 | Interval between two ingredient restocks, in milliseconds |

Missing, invalid or non-positive arguments print the usage and exit with code 84.

### Shell commands

| Input | Effect |
|---|---|
| `TYPE SIZE xN[; TYPE SIZE xN ...]` | Order pizzas. Types: `regina`, `margarita`, `americana`, `fantasia`. Sizes: `S`, `M`, `L`, `XL`, `XXL` |
| `status` | List open kitchens with their pid and pending pizzas out of capacity |
| `exit` or `quit` | Stop the reception and send a close message to every kitchen |

Example session (2 cooks per kitchen, so a capacity of 4 pizzas):

```
$ ./plazza 0.5 2 1000
Plazza - type an order, 'status', or 'exit'
regina XXL x2; fantasia M x1
[Reception] 3 pizza(s) ordered
[Reception] Kitchen 1 opened (pid 2161)
status
Active kitchens: 1
 Kitchen 1 (pid 2161): 3/4 pizzas

[Done] Pizza #1 (Regina XXL) ready!

[Done] Pizza #0 (Regina XXL) ready!

[Done] Pizza #2 (Fantasia M) ready!
status
Active kitchens: 0
```

An invalid order prints an error and the shell keeps running, for example `Error: Incomplete order: 'bad order'`.

## Project structure

```
include/, src/
├── core/         # Mutex, ScopedLock, ConditionVariable, Thread, ThreadPool, Process
├── ipc/          # Message (binary packing) and Channel (pair of pipes)
├── pizza/        # PizzaOrder: types, sizes, ingredients, cooking times
├── kitchen/      # Kitchen process loop and Ingredients stock with restock thread
├── reception/    # Parser and Reception (shell, dispatcher, listener)
└── main.cpp      # argument checks and entry point
Makefile
```

## Known limitations

- `status` shows the reception's own counters. The kitchens already answer a `StatusRequest` message, but the reception does not send it yet, so cook activity and ingredient stock are not displayed.
- Messages are packed with `memcpy` of the whole struct. This works between a parent and its forked children (same binary, same layout) but is not a portable wire format.
- A cook polls the stock every 50 ms while ingredients are missing, instead of waiting on a condition variable signalled by the restock thread.
- There is no log file and no automated test suite.

## My role

Built in 3 weeks at Epitech (module G-CCP-400), graded A. I worked across the entire project and master every technical part of it:

- **Process management**: `fork`, file descriptor hygiene in the child, liveness checks, automatic kitchen shutdown.
- **Multithreading**: thread pool with a bounded queue, restock thread, reception listener thread.
- **Synchronization**: mutexes, RAII locks, condition variables, atomics, atomic multi-ingredient consumption.
- **Inter-process communication**: pipe-based channels, length-prefixed binary messages, `select()` multiplexing.
- **Scheduling logic**: least-loaded dispatch, refusal and redispatch, on-demand kitchen creation.
- **Software design**: RAII wrappers over system primitives, strict input parsing, error handling with exit code 84.

### Team

Team of 2 at Epitech.

