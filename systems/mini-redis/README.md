# Mini Redis · local TCP key-value store

Set a city with a two-second lifetime. A read at 1,999 ms returns the value. At exactly 2,000 ms it returns a miss. A monotonic clock lets tests model both cases without sleeping.

## Run and verify

From the repository root on Linux with GCC and POSIX threads, run

```sh
cd systems/mini-redis
g++ -std=c++17 -pthread -Wall -Wextra -Werror -DTEST main.cpp -o /tmp/mini-redis
timeout 15 /tmp/mini-redis
```

[Implementation, demo and tests](main.cpp) share one translation unit. Omit `-DTEST` for just the demo. Keep assertions enabled for tests. A successful test run exits with status 0.

**Test coverage** — Exact TTL boundary, overwrites, invalid TTL, delete misses, capacity rejection and expiry reclamation.

## UML class diagram

```mermaid
classDiagram
    class Store {
        -data
        +execute()
    }
    class Entry {
        value
        expires
    }
    class Socket {
        fd
    }
    Store *-- Entry : ordered map
    Socket ..> Store : request via serve
```

## UML sequence diagram

```mermaid
sequenceDiagram
    participant Client
    participant Server
    participant Store
    Client->>Server: SET city Supaul EX 2
    Server->>Store: Execute with monotonic time
    Store->>Server: Return +OK
    Client->>Server: GET city after two seconds
    Server->>Store: Check deadline and erase expired entry
    Server->>Client: Return -MISS
```

## Complexity

For N keys and bounded lines, ordinary commands take O(log(N+1)) plus constant work. A new key at capacity triggers an O(N) expiry sweep. Storage is O(N), capped at 1,024 entries.

## Interview question

**Why use lazy expiry and a capacity sweep?**

Lazy deletion keeps ordinary requests simple. Expired keys that are never read can occupy slots, so a full store sweeps before refusing a new key. A large server would budget this work across requests.

## Scope

Linux loopback only, one client at a time, one newline-terminated request per connection. This custom protocol is incompatible with Redis RESP. No authentication, persistence or remote deployment. A slow sender can hold the single worker.

## Try the TCP server

After compiling above, start `/tmp/mini-redis --serve`. In another terminal run the following smoke test. Stop the server with Ctrl+C.

```python
import socket

for command, expected in [
    ("SET city Supaul EX 60", "+OK"),
    ("GET city", "+Supaul"),
    ("DEL city", ":1"),
    ("GET city", "-MISS"),
]:
    with socket.create_connection(("127.0.0.1", 6389), timeout=2) as client:
        client.sendall((command + "\n").encode())
        with client.makefile() as reply:
            assert reply.readline().strip() == expected
```

Use uppercase commands and single-token keys and values. EX accepts 1 to 86,400 seconds. Lines over 1,024 bytes close the connection. Invalid syntax returns `-ERR` and a full store returns `-FULL`.
