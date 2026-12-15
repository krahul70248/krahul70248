# Token bucket with discrete refill

A burst of two requests is allowed at time zero. At 99 ms the bucket is empty. At 100 ms one token becomes available. The caller supplies monotonic milliseconds, making boundary tests deterministic.

## Run and verify

From the repository root on Linux with GCC and POSIX threads, run

```sh
cd systems/rate-limiter
g++ -std=c++17 -pthread -Wall -Wextra -Werror -DTEST main.cpp -o /tmp/rate-limiter
timeout 15 /tmp/rate-limiter
```

[Implementation, demo and tests](main.cpp) share one translation unit. Omit `-DTEST` for just the demo. Keep assertions enabled for tests. A successful test run exits with status 0.

**Test coverage** — Weighted requests, refill boundaries, saturation, extreme timestamps and 32 workers sharing five tokens.

## UML class diagram

```mermaid
classDiagram
    class TokenBucket {
        -tokens
        -interval
        -anchor
        +allow()
    }
    class Mutex {
        lock()
        unlock()
    }
    TokenBucket *-- Mutex : gate
```

## UML sequence diagram

```mermaid
sequenceDiagram
    participant Client
    participant Bucket
    participant Gate
    Client->>Bucket: Request at 99 ms
    Bucket->>Gate: Lock and compute full intervals
    Bucket->>Client: Deny with zero tokens
    Client->>Bucket: Retry at 100 ms
    Bucket->>Bucket: Add one token and consume it
    Bucket->>Client: Allow
```

## Complexity

Each decision uses O(1) work and space, excluding mutex wait. No refill thread or request history is needed.

## Interview question

**Why advance the anchor by complete intervals?**

Resetting it to every request time discards partial progress. Repeated requests just before a boundary could prevent refill indefinitely. Advancing by whole intervals retains the remainder.

## Scope

One shared bucket per instance. Refills follow a fixed schedule. Supply trusted nondecreasing times. A shared cross-server quota needs an atomic external store.
