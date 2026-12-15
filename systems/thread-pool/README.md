# Thread pool with futures

Three workers can execute many tasks without creating a new thread for each submission. A future carries either the result or the exception back to the caller.

## Run and verify

From the repository root on Linux with GCC and POSIX threads, run

```sh
cd systems/thread-pool
g++ -std=c++17 -pthread -Wall -Wextra -Werror -DTEST main.cpp -o /tmp/thread-pool
timeout 15 /tmp/thread-pool
```

[Implementation, demo and tests](main.cpp) share one translation unit. Omit `-DTEST` for just the demo. Keep assertions enabled for tests. A successful test run exits with status 0.

**Test coverage** — Exception propagation, draining 1,000 futures, repeated close, rejected late tasks and zero workers.

## UML class diagram

```mermaid
classDiagram
    class ThreadPool {
        -jobs
        -workers
        +submit()
        +close()
        -run()
    }
    class Worker {
        join()
    }
    class PackagedTask {
        invoke()
    }
    class Future {
        get()
    }
    ThreadPool *-- Worker
    ThreadPool o-- PackagedTask
    PackagedTask ..> Future : publishes result
```

## UML sequence diagram

```mermaid
sequenceDiagram
    participant Caller
    participant Pool
    participant Worker
    participant Future
    Caller->>Pool: Submit task
    Pool->>Caller: Return future
    Pool->>Worker: Notify one worker
    Worker->>Worker: Pop under lock and execute outside it
    Worker->>Future: Store result or exception
    Caller->>Future: Read result
```

## Complexity

Queue operations are O(1) excluding scheduling, allocation, task construction and lock wait. With W workers and Q pending jobs, pool storage is O(W+Q) for bounded-size tasks. Destruction waits for all work and joins W threads.

## Interview question

**How does shutdown avoid dropping queued work?**

Close marks the queue closed and wakes all workers. Each worker drains available jobs before exiting. The destructor joins every worker. The same cleanup handles partial worker creation.

## Scope

Unbounded FIFO work queue. Keep destruction on the owning thread. Tasks must not wait for children on a fully occupied pool. Completion order can differ from submission order.
