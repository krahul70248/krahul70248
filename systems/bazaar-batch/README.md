# BazaarBatch · When should three shops buy together?

A system design case study inspired by small garment-accessory shops in Kunauli, Bihar. This Python and SQLite prototype lets an organizer compare a supplier quote, collect commitments and freeze a cost breakdown. All figures are synthetic.

**A group can save ₹405 while one member loses ₹35.** BazaarBatch catches that case before anyone commits to the final purchase.

## Three shops, one lace supplier

The supplier quotes ₹95 per roll from 50 rolls and ₹82 from 100. Each tier applies to the entire order. Delivery costs ₹300. Each shop's alternative is its own delivered price for the same product and quantity.

| Shop | Rolls | Buying alone | Share of delivery | Pooled bill | Saved |
| --- | ---: | ---: | ---: | ---: | ---: |
| A | 40 | ₹4,400 | ₹120 | ₹3,400 | ₹1,000 |
| B | 35 | ₹3,430 | ₹105 | ₹2,975 | ₹455 |
| C | 25 | ₹2,625 | ₹75 | ₹2,125 | ₹500 |
| **Total** | **100** | **₹10,455** | **₹300** | **₹8,500** | **₹1,955** |

With A and B alone, each roll costs ₹95 plus ₹4 freight. B already pays ₹98 delivered. Adding C unlocks the lower tier and brings the delivered price to ₹85. This is why the order of decisions matters.

## Run in VS Code

From the repository root with Python 3.10+ installed, open the integrated terminal. On Windows use `py` if `python` is unavailable. No external packages or API keys are required.

```sh
cd systems/bazaar-batch
python demo.py
python compare.py shops.csv --freight 300 --tier 50:95 --tier 100:82
python -m unittest -v
```

Edit a local copy of [shops.csv](shops.csv) in Excel and save as UTF-8 CSV. Use fictional shop IDs and delivered prices in rupees. Keep supplier quotes and shop details private. The [calculator](compare.py) reads the file without storing it. [The transaction demo](demo.py) creates a temporary database and deletes it on exit.

| Experiment | Expected outcome |
| --- | --- |
| Remove C | BLOCKED · B loses ₹35 |
| Raise freight to ₹1,600 with all shops | BLOCKED · B saves ₹0 even though the group saves ₹655 |
| Replace both tiers with `--tier 110:80` | SHORT · 10 more rolls needed |
| Use the original file and rates | READY · each shop saves money |

## High-level design

```mermaid
flowchart TD
    A[Excel CSV] --> B[Quote calculator]
    B --> C[Pricing and freight rules]
    D[Organizer demo] --> E[Market transaction]
    E --> C
    E --> F[(SQLite)]
    C --> G[Per-shop cost and savings]
```

The calculator is a read-only simulation. Market uses the same pricing function inside a write transaction so a stale calculation cannot decide the final receipt. This is a local prototype. FINAL records a decision only. It sends no supplier order and moves no money.

## Low-level design

```mermaid
classDiagram
    class Offer {
        shop
        units
        solo_unit
    }
    class Market {
        path
        clock
        create()
        submit()
        connect()
    }
    class SQLite {
        campaigns
        offers
        commands
    }
    Market ..> Offer : validates
    Market --> SQLite : transactional writes
```

[batch.py](batch.py) separates the pure quote function from persistence. Each campaign fixes a single SKU, supplier, deadline, freight charge and price schedule. Shop IDs are case-sensitive. One shop can submit once per campaign. Input prices use integer paise after conversion.

| Table | Key | Invariant |
| --- | --- | --- |
| campaigns | id | One set of terms and at most one final receipt |
| offers | campaign, shop | One commitment per shop |
| commands | campaign, token | Retrying the same payload returns the original result |

### The missing paisa

For each shop, divide freight in paise times its quantity by total quantity. Keep the integer quotient. Give leftover paise to the largest remainders, breaking ties by shop ID. With three equal shares and one paisa, A pays it. The sum always matches the freight invoice. Stable tie-breaking is easy to audit but can favor the same IDs over repeated purchases.

### What if two people tap Confirm?

```mermaid
sequenceDiagram
    participant Client
    participant Market
    participant DB as SQLite
    Client->>Market: Confirm with token K
    Market->>DB: BEGIN IMMEDIATE and look up K
    alt Existing token and matching payload
        DB-->>Market: Original response
    else New command
        Market->>DB: Read terms and commitments
        Market->>Market: Recompute each shop's savings
        Market->>DB: Store response and receipt if ready
    end
    Market->>DB: Commit
    Market-->>Client: Decision
```

- A join returning READY leaves the campaign open. Call `market.submit("lace", "confirm-1")` without an offer to finalize. SHORT and BLOCKED leave it open.
- Replaying an earlier SHORT still returns SHORT. Use a fresh token for a new decision. Conflicting payloads on an existing token raise an error.
- A join racing a close either enters the frozen receipt or is rejected after closure. Another close returns the frozen receipt. New commands expire at the deadline, while previous responses remain replayable.
- If the process fails between writing a receipt and recording the command, the transaction rolls back. If the response is lost after commit, the caller can retry with the same token.

## Complexity and scaling

For N shops and T tiers, one quote costs O(N log N + T log T) time and O(N + T) working space. A complete receipt is O(N). Saving every growing response makes replay storage O(N²) across N joins, plus O(N) per extra full-size response.

SQLite serializes writers across campaigns. A long quote can make another writer hit the 10-second lock timeout. For a larger deployment, measure lock wait and retry rates first. Move to a relational database with a transaction locking the campaign row before every join or close. Keep unique keys and store compact command acknowledgements or immutable snapshot references. Independent campaigns can then progress concurrently.

For real orders, add authenticated shop membership, private quotes, supplier stock reservations and explicit consent to a versioned final quote. Record a supplier-order event in the same transaction as the receipt. A worker can retry delivery using a supplier idempotency key. Reconcile uncertain outcomes before placing another order.

## Testing and interview notes

[Ten tests](test_batch.py) include 1,000 seeded baskets, reversed input order, 12 simultaneous retries, a last-join race, restart recovery and an injected database failure. Run them locally before changing the allocation policy. These tests do not measure production throughput.

**Why require strictly positive savings?** A shop that breaks even takes on coordination costs without a price benefit. The rule is a business choice. A cooperative might allow break-even participation with consent.

**Why block the whole group?** Removing the losing shop changes quantity and may lose the discount. An alternative design could search for a smaller viable group and request fresh consent. The current implementation keeps all commitments together.

**How would you explain it in an interview?** “I modeled a group purchase as a transaction. The tricky part was that an order could save money overall while costing one participant more. I checked savings per shop, split delivery down to the last paisa and tested what happens when a retry arrives during checkout.”

**Limits** — The organizer is trusted. There is no authentication, withdrawal workflow, tax engine, payment processing or supplier integration. Use a new campaign to revise commitments. The sample savings are illustrative and have not been measured in a real shop.
