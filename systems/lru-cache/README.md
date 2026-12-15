# Least recently used cache

With two slots, write 1 and 2, read 1, then write 3. The victim is 2 because reads change recency. A hash table locates list nodes and the list keeps the hottest key first.

## Run and verify

From the repository root on Linux with GCC and POSIX threads, run

```sh
cd systems/lru-cache
g++ -std=c++17 -pthread -Wall -Wextra -Werror -DTEST main.cpp -o /tmp/lru-cache
timeout 15 /tmp/lru-cache
```

[Implementation, demo and tests](main.cpp) share one translation unit. Omit `-DTEST` for just the demo. Keep assertions enabled for tests. A successful test run exits with status 0.

**Test coverage** — Read promotion, updates, zero and negative values, zero capacity and 10,000 single-slot replacements.

## UML class diagram

```mermaid
classDiagram
    class LruCache {
        -capacity
        +get()
        +put()
    }
    class Order {
        front
        back
        splice()
    }
    class Index {
        find()
        erase()
    }
    LruCache *-- Order : list
    LruCache *-- Index : hash table
    Index --> Order : stable iterators
```

## UML sequence diagram

```mermaid
sequenceDiagram
    participant Client
    participant Cache
    participant Index
    participant Order
    Client->>Cache: Read 1
    Cache->>Index: Find iterator
    Cache->>Order: Move node to front
    Client->>Cache: Write 3
    Cache->>Order: Insert at front
    Cache->>Index: Remove key 2
    Cache->>Order: Drop tail
```

## Complexity

For capacity C, get and put take expected O(1) time and worst-case O(C) with hash collisions or rehashing. Space is O(C) plus fixed container overhead.

## Interview question

**Why disable copying?**

Copying the index would preserve iterators into the original list. A correct copy needs to rebuild the index. Splicing inside one list keeps existing iterators valid.

## Scope

Integer keys and values, single-threaded. Even a successful read mutates order, so concurrent access needs synchronization.
