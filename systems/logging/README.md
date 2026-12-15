# Logging with subscriber snapshots

One event can reach several destinations. The logger filters by severity, snapshots the registered callbacks and invokes them outside the registry lock. A failing sink increments a failure count while later sinks still run.

## Run and verify

From the repository root on Linux with GCC and POSIX threads, run

```sh
cd systems/logging
g++ -std=c++17 -pthread -Wall -Wextra -Werror -DTEST main.cpp -o /tmp/logging
timeout 15 /tmp/logging
```

[Implementation, demo and tests](main.cpp) share one translation unit. Omit `-DTEST` for just the demo. Keep assertions enabled for tests. A successful test run exits with status 0.

**Test coverage** — Filtering, singleton identity, throwing subscribers, 16 writers and registration during dispatch.

## UML class diagram

```mermaid
classDiagram
    class Logger {
        -minimum
        -sinks
        +instance()
        +subscribe()
        +log()
    }
    class Sink {
        callback()
    }
    class Level {
        Debug
        Info
        Error
    }
    Logger o-- Sink : callbacks
    Logger --> Level : filters
```

## UML sequence diagram

```mermaid
sequenceDiagram
    participant Writer
    participant Logger
    participant Registry
    participant Sink
    Writer->>Logger: Log error
    Logger->>Registry: Copy subscribers under lock
    Registry->>Logger: Release lock
    Logger->>Sink: Invoke callback
    Sink->>Logger: Return or throw
    Logger->>Writer: Return failure count
```

## Complexity

Filtered events take O(1). For S bounded-size callbacks, dispatch takes O(S) work and temporary space plus callback costs. Registration is amortized O(1).

## Interview question

**Why keep an injectable logger alongside a singleton?**

The shared instance is convenient for the demo. Independent instances let tests choose thresholds and subscribers without contaminating other tests. Snapshotting permits a callback to register a new sink for the next event.

## Scope

Synchronous observer dispatch. Callbacks can run concurrently and must protect shared state. Use shared ownership for persistent sink state because callbacks are copied. No global event ordering or file rotation.
