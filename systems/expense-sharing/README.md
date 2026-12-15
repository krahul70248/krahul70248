# Shared expenses and debt settlement

A pays 100 paise for A, B and C. Sorted names make the remainder deterministic. A owes 34 paise of the expense, so B and C each reimburse A 33 paise.

## Run and verify

From the repository root on Linux with GCC and POSIX threads, run

```sh
cd systems/expense-sharing
g++ -std=c++17 -pthread -Wall -Wextra -Werror -DTEST main.cpp -o /tmp/expense-sharing
timeout 15 /tmp/expense-sharing
```

[Implementation, demo and tests](main.cpp) share one translation unit. Omit `-DTEST` for just the demo. Keep assertions enabled for tests. A successful test run exits with status 0.

**Test coverage** — Rounding, outside payers, invalid groups, overflow rejection and offsetting expenses.

## UML class diagram

```mermaid
classDiagram
    class Ledger {
        -net
        -total
        +split()
        +plan()
    }
    class Transfer {
        from
        to
        paise
    }
    Ledger ..> Transfer : produces
```

## UML sequence diagram

```mermaid
sequenceDiagram
    participant Payer
    participant Ledger
    participant Planner
    Payer->>Ledger: Split 100 paise
    Ledger->>Ledger: Credit A and debit 34, 33, 33
    Planner->>Ledger: Request settlement
    Ledger->>Planner: Return two transfers of 33 paise
```

## Complexity

For P people and G participants, split copies the balances in O(P) and updates them in O(G log(P+G+1)). Planning takes O(P) time and space. Names are treated as bounded strings.

## Interview question

**Does greedy settlement minimize the number of transfers?**

No. Each transfer clears at least one nonzero balance, giving at most P−1 transfers for P participants with nonzero balances. Different pairings can use fewer transfers.

## Scope

Equal shares and one currency in integer paise. A plan is a proposal. It does not execute payments. Cumulative accepted spending is capped at INT64_MAX paise.
