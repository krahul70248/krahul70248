# Bounded FIFO message queue

When a consumer falls behind, a full buffer blocks producers. Closing rejects new messages but lets the consumer drain the remaining items before it sees end of stream.

## Run and verify

From the repository root on Linux with GCC and POSIX threads, run

```sh
cd systems/message-queue
g++ -std=c++17 -pthread -Wall -Wextra -Werror -DTEST main.cpp -o /tmp/message-queue
timeout 15 /tmp/message-queue
```

[Implementation, demo and tests](main.cpp) share one translation unit. Omit `-DTEST` for just the demo. Keep assertions enabled for tests. A successful test run exits with status 0.

**Test coverage** — FIFO ordering for 10,000 messages through three slots, close with a full or empty queue, draining and rejected sends.

## UML class diagram

```mermaid
classDiagram
    class MessageQueue {
        -items
        -capacity
        -closed
        +send()
        +receive()
        +close()
    }
    class ConditionVariable {
        wait()
        notify_one()
        notify_all()
    }
    MessageQueue *-- "2" ConditionVariable : readable and writable
```

## UML sequence diagram

```mermaid
sequenceDiagram
    participant Producer
    participant Queue
    participant Consumer
    Producer->>Queue: Send while full
    Queue->>Queue: Wait and release mutex
    Consumer->>Queue: Receive oldest item
    Queue->>Producer: Wake on available capacity
    Producer->>Queue: Enqueue and signal readable
    Consumer->>Queue: Drain after close
```

## Complexity

Send and receive take O(1) queue work excluding blocking. Capacity C bounds stored messages to O(C). Close wakes all waiters.

## Interview question

**Why check a predicate after waking?**

Another producer can take the free slot before this thread reacquires the mutex. A predicate rechecks capacity or closure and also handles spurious wakeups.

## Scope

In-process integer messages. Close and join callers before destruction. There is no persistent replay, fairness guarantee or acknowledgement protocol.
