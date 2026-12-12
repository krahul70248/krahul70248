# Vigilens — Engineering verification

**12 December 2026 · B.Tech capstone, IIIT Lucknow**

[Live deployed application](https://vigilens-inky.vercel.app/) | [Local-only performance probe](local-load-test.mjs)

## Live functional smoke checks

Read-only browser verification using an authorized signed-in test account and existing test community content. No production records were created or modified during this check. These are manual UI observations, not automated regression test results.

| Check | Observed result |
| --- | --- |
| Signed-in navigation | Home, Explore, Communities, Notifications and profile controls rendered. |
| Community listing | Active issue listing loaded with status and sorting controls. |
| Delayed filter | Switching to Delayed updated the tab and displayed its empty state. |
| Community admin panel | General, Members and Reports tabs appeared, with community settings and photo controls. |
| Issue detail | An existing acknowledged issue opened with reporter update, severity rating and comment controls. |
| Issue management controls | Start work, Resolve issue and Mark not actionable actions were available for the authorized administrator; no transition was executed. |
| Evidence upload controls | Add photo and video controls rendered with stated limits; transfers were not repeated in this smoke check. |

## Performance test harness

A small dependency-free Node.js 20+ HTTP probe is included for reproducible testing of an **isolated local Vigilens deployment**. It refuses non-loopback destinations, limits concurrency to 20, avoids redirects, and reports response codes, errors, throughput and latency percentiles.

### Harness verification (not Vigilens performance)

A throwaway local HTTP fixture returned a static 200 response. The probe ran 30 requests with concurrency 5: **30/30 HTTP 200, zero errors**. The non-loopback guard also rejected the live Vercel URL before any request. This validates the harness, not the actual application's speed, database capacity or security.

### Run against the real application once source access is available

1. Obtain the team source repository and follow its setup guide.
2. Use an isolated local Next.js instance, a disposable test database and synthetic test records. Disable external email/media writes or use dedicated test services.
3. Start the app on a loopback address. Run the probe from this documentation repository:

```bash
VIGILENS_BASE_URL=http://127.0.0.1:3000 REQUESTS=100 CONCURRENCY=5 node docs/vigilens/local-load-test.mjs
```

4. Repeat at concurrency 10 and 20 under the same conditions. Record request count, response status, error rate, p50/p95/p99, throughput and environment. A public page probe alone does not measure authenticated workflows. Use separately authorized test fixtures and source-level integration tests for membership, authorization, concurrent voting, lifecycle transitions and uploads.

## Scope and outstanding evidence

- The original team repository has not yet been made available to this profile, so source audit, build, unit/integration tests, CI and application load measurements are **pending**.
- No production stress testing was performed. The live app is a shared team deployment.
- Project architecture and technology stack come from the capstone presentation; they are not independently verified against a source checkout.
- Existing community content includes test examples and public-source follow-ups; it does not establish real-world adoption or actual incident resolution.
