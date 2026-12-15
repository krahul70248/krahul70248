# Systems engineering lab

Start with **[BazaarBatch](./bazaar-batch/)**, a Python and SQLite case study in group purchasing. Try a [three-shop basket](./bazaar-batch/shops.csv), change delivery costs and inspect the decision for each shop.

## Study paths

| Topic | Start here | Follow-up |
| --- | --- | --- |
| Concurrency | [Seat booking](./seat-booking/) | [Parking lot](./parking-lot/) |
| Queues and scheduling | [Elevator](./elevator/) | [Message queue](./message-queue/) and [thread pool](./thread-pool/) |
| Storage | [LRU cache](./lru-cache/) | [In-memory database](./memory-db/) and [Mini Redis](./mini-redis/) |
| Service behavior | [Rate limiter](./rate-limiter/) | [Logging](./logging/) |
| Money and rounding | [Expense sharing](./expense-sharing/) | [BazaarBatch](./bazaar-batch/) |

## Run from the repository root

Python 3.10+ with the standard library

```sh
python -m unittest discover -s systems/bazaar-batch -v
python systems/bazaar-batch/demo.py
```

C++17 on Linux with GCC and GNU coreutils

```sh
bash systems/check.sh
```
