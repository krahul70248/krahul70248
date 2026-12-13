# JAN-DRISHTI · From an approval to a better question

[Live pilot](https://jan-drishti-gules.vercel.app/) · [Public audit explorer](https://jan-drishti-gules.vercel.app/#audits) · [Service guide](https://jan-drishti-gules.vercel.app/#schemes) · [Report and track](https://jan-drishti-gules.vercel.app/#complaints)

## A road to Kunauli

The Majhari Chowk–Kunauli Bazar road via Dagmara appears in the [public evidence response](https://jan-drishti-gules.vercel.app/api/ledger?view=evidence) under `JD-PUB-RCD-4749-S-2026`. Look for the record ID, then compare its financial fields and linked documents.

| Question | What the reviewed record establishes |
| --- | --- |
| What does the approval cover? | The full 25.353 km corridor. Assigning the entire amount to one village would misstate the scope. |
| How much was approved? | Approximately ₹126.24 crore. |
| How much was independently verified as spent? | That field is missing. Showing a zero would introduce a claim the evidence cannot support. |
| What would close the gap? | Payment vouchers, a measurement book and a dated inspection tied to the work reference. |

## How the public view works

```mermaid
flowchart TD
  A["Citizen browser"] --> B["Vercel public API"]
  B --> C["Reviewed project snapshots"]
  B --> D["SQLite evidence read model"]
  C --> E["Browser checks release hashes"]
  D --> E
  E --> F["Evidence view and source links"]
```

The pilot serves reviewed records in JavaScript and JSON. The evidence handler builds its SQLite read model in memory from the reviewed release. Stable record order makes a hash chain reproducible after a restart. Browser checks can detect disagreement between release data and the expected hashes. They cannot establish whether the work happened.

## Try two reads

1. Open [the public projects endpoint](https://jan-drishti-gules.vercel.app/api/v1/public/projects). Check the review date and completeness flag before interpreting the rows.
2. Open [the public evidence endpoint](https://jan-drishti-gules.vercel.app/api/ledger?view=evidence). The record set includes budget and regional entries alongside projects, so its count is larger.

The 14 December 2026 check returned 71 reviewed work, plan and project entries and 101 public evidence entries. These counts describe the release. They are not a count of completed works.

## Reproduce the spending check

The [sample client](spending.mjs) is a small, independent example that uses the public response. It runs on Node.js 24 without dependencies. From a checkout of [this profile repository](https://github.com/krahul70248/krahul70248), run these commands.

```sh
cd docs/jan-drishti
node --test spending.test.mjs
node spending.mjs
```

The first command after changing directory runs [four offline tests](spending.test.mjs). The second requests the live public ledger. To repeat the check on a saved response, use `node spending.mjs snapshot.json`.

| Work entries in the 0.32.2 snapshot | Count |
| --- | ---: |
| Unknown reported expenditure | 69 |
| Reported zero | 2 |
| Reported positive amount | 0 |
| Total reviewed work entries | 71 |

I check for `null` before comparing amounts. In JavaScript, converting `null` with `Number()` would turn an unknown into a zero. The client also rejects duplicate IDs, changed units and unexpected values. It counts reported fields only. It cannot prove that no money was spent. The live totals may change with a new release.

## Boundaries

The [health response](https://jan-drishti-gules.vercel.app/api/health) identifies the read-only public pilot. The complaint guide helps residents prepare a question and reach the issuing portal. That portal handles official submission and acknowledgement. Use fictional data for demonstrations.

The implementation repository is private. This public walkthrough and the working demo are available without repository access.
