# Seat booking under contention

Two customers select seat 7. The first gets a five-minute hold. Their payment response arrives late, after another customer has reserved that seat. How do we prevent the old response from confirming the new customer's booking?

Each successful hold gets a fresh token. The ledger checks both the token and the deadline under the same mutex before changing the seat.

```mermaid
stateDiagram-v2
    [*] --> Available
    Available --> Held : hold
    Held --> Available : cancel or expire
    Held --> Confirmed : confirm before deadline
```

## Run the tests

From the repository root with a C++17 compiler and POSIX threads, run

```sh
cd systems/seat-booking
g++ -std=c++17 -Wall -Wextra -Werror -pthread tests.cpp -o /tmp/seat-tests
/tmp/seat-tests
```

Keep assertions enabled. [The test suite](tests.cpp) advances a fake clock to one millisecond before expiry and then to the exact deadline. A separate test releases 32 threads together and checks that exactly one acquires the same seat.

## Design walkthrough

| Component | Responsibility |
|---|---|
| [SeatLedger](booking.hpp) | Own the seats for one show and serialize every check and update |
| Seat | Keep the current token, deadline and confirmation flag private |
| Timer | Supply monotonic time in the application and controlled time in tests |

Seats are zero-indexed. Invalid indices throw `std::out_of_range`. A busy seat returns an empty optional. Invalid or repeated confirm and cancel calls return false. Confirmed bookings are final in this model.

Expiry is lazy. At the deadline the old token loses its rights, even if no background job has cleared the seat. The next hold overwrites the expired record.

## Interview questions

**Why lock the entire ledger?** It keeps token allocation and seat updates atomic. Each operation takes constant work after acquiring the lock, with O(number of seats) storage. Unrelated seats can block each other. For higher contention, partition seats into independently locked groups and keep token allocation safe.

**Would this work across multiple servers?** Each process has its own mutex and memory. A shared database would need a conditional update checking the show, seat, hold identity and database time in one transaction. A late payment would also need reconciliation.

**Can the client use the token as authentication?** No. It is a predictable version identifier scoped to one ledger lifetime. A real API must verify ownership and persist bookings across restarts.
