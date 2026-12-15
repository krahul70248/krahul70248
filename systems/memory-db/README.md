# In-memory directory with a secondary index

Move record 1 from Lucknow to Supaul and remove record 2 in one transaction. Readers see only committed rows. Commit rebuilds the city index before publishing the replacement state.

## Run and verify

From the repository root on Linux with GCC and POSIX threads, run

```sh
cd systems/memory-db
g++ -std=c++17 -pthread -Wall -Wextra -Werror -DTEST main.cpp -o /tmp/memory-db
timeout 15 /tmp/memory-db
```

[Implementation, demo and tests](main.cpp) share one translation unit. Omit `-DTEST` for just the demo. Keep assertions enabled for tests. A successful test run exits with status 0.

**Test coverage** — Read visibility, rollback, deletion, city changes, stale index removal and invalid transaction transitions.

## UML class diagram

```mermaid
classDiagram
    class Directory {
        -rows
        -cities
        -staged
        +begin()
        +put()
        +erase()
        +rollback()
        +commit()
        +find()
    }
    class Rows {
        id
        city
    }
    class Index {
        city
        ids
    }
    Directory *-- Rows : committed and staged
    Directory *-- Index : committed city lookup
```

## UML sequence diagram

```mermaid
sequenceDiagram
    participant Client
    participant Directory
    participant Index
    Client->>Directory: Begin and copy rows
    Client->>Directory: Change city and erase record
    Client->>Directory: Commit
    Directory->>Index: Build replacement from staged rows
    Directory->>Directory: Swap rows and index
    Client->>Directory: Query new city
```

## Complexity

For N rows, C cities and K matches, begin takes O(N), primary lookup and staged writes O(log(N+1)) plus constant work, and city lookup O(log(C+1)+K) plus constant work. Commit takes O(N log(N+1)) for the rebuild plus linear disposal of old state. Rollback destroys staged rows in linear time. Space is O(N) for bounded city names.

## Interview question

**Why rebuild the index at commit?**

It keeps rollback simple and avoids publishing a partially updated index if allocation fails. For write-heavy workloads, tracking changed rows would reduce rebuild cost at the expense of more rollback logic.

## Scope

Single-threaded, one active transaction, committed-only reads even by the writer. No persistence, nested transactions or crash recovery.
