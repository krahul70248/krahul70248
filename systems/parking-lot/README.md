# Parking lot · C++17 low-level design

A bike takes the last car bay. When it leaves, which rate applies and which kind of bay becomes available?

The vehicle determines the fee. The physical layout determines which free pool gets the bay back. Keeping those two facts separate prevents a car bay from silently becoming a bike bay.

## Run locally

From the repository root, use GNU Make and a C++17 compiler with POSIX threads.

```sh
cd systems/parking-lot
make demo
make check
```

[Demo](demo.cpp) output

```text
Bikes parked in bays: 0 (bike), 1 (car overflow)
CAR1 must wait
BIKE2 paid INR 20 for 61 minutes
CAR1 now occupies bay 1
```

## Rules and API

- Provide a fixed list of bay sizes. Indices start at zero. Bikes prefer the lowest free bike index, then the lowest free car index. Cars only use car bays. Overflow can reduce car availability.
- Call `enter(plate, vehicle, now)` with 1–16 uppercase ASCII letters or digits and a trusted nonnegative minute count. One plate can hold one active ticket. The result is a ticket or a typed error.
- Call `exit(id, now)` with the same time scale. An early timestamp or a stale ticket cannot release a bay. Success returns a receipt and retires the ticket.
- The sample tariff charges ₹10 per bike or ₹30 per car per started hour, with a one-hour minimum. At 60 minutes a car costs ₹30. At 61 minutes it costs ₹60. No external payment is processed.

## UML class diagram

[ParkingLot](parking.hpp) owns the active visits. Pricing is a compile-time Strategy selected by the caller. The test suite supplies a flat tariff without changing allocation.

```mermaid
classDiagram
    class ParkingLot {
        -layout
        -freeBays
        -visits
        -inside
        -gate
        +enter(plate, vehicle, now)
        +exit(id, now)
    }
    class Visit {
        plate
        vehicle
        arrival
    }
    class Ticket {
        id
        bay
    }
    class Receipt {
        duration
        rupees
    }
    class Hourly {
        +calculateFee(vehicle, duration)
    }
    ParkingLot "1" *-- "0..*" Visit
    Visit *-- Ticket
    Receipt *-- Ticket : copy
    ParkingLot ..> Hourly : default pricing
    ParkingLot ..> Receipt : returns
```

## UML sequence diagram

```mermaid
sequenceDiagram
    participant Gate
    participant Lot as ParkingLot
    participant Rate as Hourly
    Gate->>Lot: enter(BIKE2, Bike, 5)
    Lot->>Lot: Lock and check plate and capacity
    alt Compatible bay available and plate absent
        Lot->>Lot: Record visit and remove bay from pool
        Lot-->>Gate: Ticket for bay 1
        Gate->>Lot: exit(ticket.id, 66)
        Lot->>Lot: Lock and validate ticket and time
        Lot->>Rate: Price bike for 61 minutes
        Rate-->>Lot: INR 20
        Lot->>Lot: Restore car bay and retire visit
        Lot-->>Gate: Receipt
    else Duplicate plate or no compatible bay
        Lot-->>Gate: Error without state change
    end
```

## Complexity

Let N be total bays and A active tickets. Plate length is bounded. Costs exclude mutex wait and assume constant-time pricing.

| Operation | Worst-case time | Reason |
|---|---|---|
| Construct | O(N log(N+1)) | Insert each index into one ordered set |
| Enter | O(log(N+1)) for N > 0 | Look up plate and insert visit in balanced trees |
| Exit | O(log(N+1)) for N > 0 | Find visit, restore bay and erase plate |
| Hourly fee | O(1) | Integer rounding |

Storage is O(N + A). The layout is fixed and at most N tickets can be active. An empty lot rejects entry in constant time.

## Automated checks

[Tests](tests.cpp) exercise size compatibility, overflow, lowest-index choice, duplicate plates, invalid input, clock reversal, stale tickets, billing boundaries and a replacement pricing policy.

Each concurrency test starts 32 workers behind a shared gate. Exactly one must succeed in each scenario.

| Scenario | Bug it would expose |
|---|---|
| Distinct plates compete for a single bay | Double allocation |
| Multiple exits present the same ticket | Duplicate receipts |
| One plate requests 32 available bays | Duplicate active visits |

## Interview walkthrough

> I keep two ordered sets of available bays and a map of active tickets. One mutex protects the whole transition because checking capacity and assigning a bay must happen together. I store the vehicle on the visit and the bay type in the layout. That lets me bill a bike correctly even when it uses a car bay.

**Why use ordered sets?** A stack could return any bay in constant time. The rule here requires the lowest available index even after arbitrary departures. Ordered sets maintain that order without rescanning the lot.

**What happens if pricing throws?** The calculation runs before any exit mutation. The ticket stays active and the lock releases through RAII. Keep the pricing policy fast and free of network calls because it runs inside the lock.

**What changes for multiple servers?** One mutex protects only one process. Persist visits and bay assignments together in a transaction, enforce unique active plates and bays, and store an idempotency key so a retried exit can retrieve the original receipt. The local demo loses state on restart and its sequential ticket IDs are scoped to one lot instance.
