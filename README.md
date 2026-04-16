# Multi-threaded Programming in C

POSIX thread and semaphore-based concurrent programs in C, exploring synchronization, bounded resource pools, and deadlock avoidance. The Dining Philosophers problem is used as the testbed — chosen because it forces the code to confront *every* hard property of multi-threaded systems: resource contention, deadlock, starvation, and liveness.

## What This Project Demonstrates

| Concept | Where |
|---------|-------|
| `pthread` lifecycle — `pthread_create`, `pthread_join`, per-thread arguments | All three programs |
| **Binary semaphores** as mutex-like locks on individual shared resources | `deadlock-avoidance.c`, `hybrid-synchronization.c` |
| **Counting semaphores** for bounded resource pools (N consumers, M < N resources) | `counting-semaphore.c`, `hybrid-synchronization.c` |
| **Deadlock avoidance** by breaking the hold-and-wait condition | `deadlock-avoidance.c`, `hybrid-synchronization.c` |
| Combining multiple synchronization primitives within the same critical section | `hybrid-synchronization.c` |
| Shared-state coordination across threads with `volatile int state[]` guarded by semaphores | All three programs |

## Concurrency Primitives

```c
#include <pthread.h>
#include <semaphore.h>
```

| Primitive | Role |
|-----------|------|
| `pthread_create` / `pthread_join` | Spawn worker threads and wait on them |
| `sem_init(&s, 0, n)` | Initialize a semaphore — `n == 1` gives a mutex, `n > 1` gives a counting pool |
| `sem_wait` / `sem_post` | Acquire / release; blocks when the count hits zero |
| `sem_getvalue` | Read the current count (diagnostic only — don't branch on it) |

## Why Dining Philosophers

Five threads around a circular table, each alternating between thinking and eating. To eat, each thread must acquire one or more shared resources held in common with its neighbors. A naive implementation deadlocks — every thread grabs a resource and waits forever for another.

The problem is canonical because any working solution has to solve, simultaneously:

1. **Resource contention** — threads fighting over shared objects
2. **Deadlock** — circular wait on multiple resources
3. **Starvation** — threads waiting indefinitely while others proceed
4. **Liveness** — every thread eventually makes progress

Each source file here is a different synchronization strategy on the same setup.

---

## The Three Implementations

### 1. [`deadlock-avoidance.c`](./deadlock-avoidance.c) — Binary Semaphores + Hold-and-Wait Prevention

Five threads contend for five binary semaphores. Each thread needs **two** of them, one on each side. Without mitigation this is the textbook deadlock: each thread grabs its left resource and spins forever on its right.

Deadlock is avoided by spinning on a condition *before* acquiring anything — a thread only proceeds when at least one neighbor is not currently mid-operation. This breaks the circular wait.

```c
sem_t forks[5];
// wait until a neighbor is free — prevents the "everyone holds one" stalemate
while (state[(p+1)%5] == 0 && state[(p+4)%5] == 0) { }
sem_wait(&forks[p]);
sem_wait(&forks[(p+4) % 5]);
```

**Technique demonstrated:** binary semaphores, shared state array as a coordination channel, hold-and-wait prevention.

---

### 2. [`counting-semaphore.c`](./counting-semaphore.c) — Bounded Resource Pool

Each thread needs one resource from a pool of **4** — but there are **5** threads. A counting semaphore initialized to 4 rate-limits access to the pool automatically: at most 4 threads can hold a resource simultaneously, the fifth blocks in `sem_wait` until a slot is released.

```c
sem_t pool;
sem_init(&pool, 0, 4);      // counting semaphore, 4 slots
sem_wait(&forks[p]);        // acquire a binary resource
sem_wait(&pool);            // blocks if all 4 pool slots are taken
```

**Technique demonstrated:** counting semaphores, resource-limit enforcement without explicit tracking. Deadlock is impossible by design because each thread holds at most one *unique* resource — no circular wait can form.

---

### 3. [`hybrid-synchronization.c`](./hybrid-synchronization.c) — Combined Primitives

The full problem: every thread needs **two** unique binary resources *and* one slot from the counting pool. Combines both earlier techniques — binary semaphores for uniqueness, counting semaphore for pool limit, neighbor-state check for deadlock avoidance.

Illustrates how real systems stack primitives: the right answer to "binary or counting semaphore?" is usually *both*, guarding different invariants in the same critical section.

---

## Building

```bash
make           # builds all three binaries
make clean     # removes them
```

Each program links against `pthread` and produces a binary matching its source name.

## Running

```bash
./deadlock-avoidance
./counting-semaphore
./hybrid-synchronization
```

Each runs in an infinite loop — interrupt with `Ctrl+C` when you've seen enough output.

## Project Structure

```
multithreaded-programming-c/
├── Makefile
├── deadlock-avoidance.c         # Binary semaphores + neighbor-state check
├── counting-semaphore.c         # Counting semaphore over a bounded pool
└── hybrid-synchronization.c     # Both primitives combined
```

## Key Takeaways

- **Binary vs counting semaphores are the same primitive with different init values.** A mutex is just `sem_init(..., 0, 1)`. A resource pool is `sem_init(..., 0, N)`. The API doesn't change — the semantics do.
- **Deadlock avoidance is cheaper at design time than at runtime.** Making a circular wait structurally impossible (as in `counting-semaphore.c`) beats detect-and-recover every time.
- **Reducing resources-per-thread eliminates whole classes of bugs.** If a thread holds at most one uniquely-named resource, you cannot deadlock. If it holds two, you must actively prevent circular wait.
- **Spinning is sometimes the right answer.** The neighbor-state spin in `deadlock-avoidance.c` is ugly but O(1) and contention-free in practice — a reminder that not every wait needs a queue.
