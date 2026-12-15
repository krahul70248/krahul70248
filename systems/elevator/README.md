# Elevator scheduling with LOOK

Start at floor 0 with requests for 5 and 2. The car serves 2 on its way to 5. Each tick moves at most one floor or closes the doors. A set coalesces duplicate calls.

## Run and verify

From the repository root on Linux with GCC and POSIX threads, run

```sh
cd systems/elevator
g++ -std=c++17 -pthread -Wall -Wextra -Werror -DTEST main.cpp -o /tmp/elevator
timeout 15 /tmp/elevator
```

[Implementation, demo and tests](main.cpp) share one translation unit. Omit `-DTEST` for just the demo. Keep assertions enabled for tests. A successful test run exits with status 0.

**Test coverage** — Invalid floors, duplicate calls, current-floor requests, intermediate stops and direction reversal.

## UML class diagram

```mermaid
classDiagram
    class Elevator {
        -floor
        -direction
        -stops
        +request()
        +tick()
    }
    class State {
        Idle
        Up
        Down
        Open
    }
    Elevator --> State : current mode
```

## UML sequence diagram

```mermaid
sequenceDiagram
    participant Rider
    participant Elevator
    participant Stops
    Rider->>Elevator: Request 5 then 2
    Elevator->>Stops: Insert both floors
    Elevator->>Elevator: Tick to floor 1
    Elevator->>Stops: Remove floor 2 on arrival
    Elevator->>Rider: Open doors at 2
    Elevator->>Elevator: Close before moving again
```

## Complexity

For K distinct stops, request and tick take O(log(K+1)) time plus constant work. Storage is O(K). Travel time also depends on physical distance.

## Interview question

**Why reverse only when no stop lies ahead?**

Serving nearby requests in the current direction avoids turning around for each new call. LOOK reverses at the final requested floor, saving a trip to the end of the shaft.

## Scope

Single-car discrete simulation using an enum state machine. Hall direction, capacity and real hardware controls are outside the model.
