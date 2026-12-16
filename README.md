# Rahul Kumar

**Software engineering · Applied AI · Open-source development**  
B.Tech. Computer Science and Artificial Intelligence, **IIIT Lucknow (Class of 2027)** 

I build practical software and focus on reliability: reproducible bugs, bounded inputs, meaningful regression tests, accessible interfaces and evidence that can be independently reviewed. I'm open to software engineering roles and internships.

**[SDE résumé (PDF)](https://krahul70248.github.io/Rahul_Kumar_SDE_Resume_Updated.pdf)** · **[Engineering portfolio](https://krahul70248.github.io/)** · [Recruiter brief](https://krahul70248.github.io/brief.html) · [LinkedIn](https://www.linkedin.com/in/rahul-kumar-k70249/) · [Email](mailto:krahul70249@gmail.com) · [Business & operations résumé](https://krahul70248.github.io/Rahul_Kumar_Business_Operations_Resume.pdf)

## Engineering at a glance

- **[3 independently merged upstream PRs](#merged-upstream-3)** — accepted changes to Aftercheck and TharOS.
- **[49 open upstream engineering PRs across 17 projects](#open-upstream-prs-49)** — submitted for maintainer review, not accepted or merged.
- **Contributor checks (15 Dec snapshot):** [Microsoft CLA — 5/5 passed](https://github.com/microsoft/knack/pull/322/checks) · [AboutCode DCO — 8/8 passed](https://github.com/aboutcode-org/container-inspector/pull/67/checks). Later submissions and hosted CI must be checked separately.
- **[Decision Compass race-condition fix](https://github.com/krahul70248/Decision-Compass/pull/1)** — three regressions reproduced before the fix; seven provider tests, build, regression suites and [PR CI](https://github.com/krahul70248/Decision-Compass/actions/runs/49608488415) passed. Merged into main; deployment pending.
- **[Engineering evidence](#engineering-evidence)** — test results, source code and status linked separately.

[Selected projects](#selected-projects) · [Engineering evidence](#engineering-evidence) · [Technical focus](#technical-focus) · [Open source](#open-source-contributions) · [How I work](#how-i-work) · [Contact](#get-in-touch)

## Selected projects

| Project | Engineering focus | Explore |
| --- | --- | --- |
| **JAN-DRISHTI** — independent civic pilot | Bihar public works records, evidence integrity and grievance guidance; separates approvals from reported expenditure | [Live pilot](https://jan-drishti-gules.vercel.app/) · [Audit explorer](https://jan-drishti-gules.vercel.app/#audits) · [Public case study](docs/jan-drishti/README.md) |
| **[BizPilot AI](https://github.com/krahul70248/BizPilot-AI)** — founder | Business analytics, inventory, cash-flow planning and consent-based AI scenarios; Workers/D1 | [Live](https://bizpilot-ai.krahul70248.workers.dev/) · [V6 CI](https://github.com/krahul70248/BizPilot-AI/actions/runs/49158430157) · [Verification](https://github.com/krahul70248/BizPilot-AI/blob/main/v6/docs/production-verification-2026-12-09.md) |
| **[VidSense AI](https://github.com/krahul70248/VidSense-AI)** | Multilingual video Q&A, reading, speaking, spaced review and browser extension | [Live](https://vidsense-ai.krahul70248.workers.dev/) · [Offline CI](https://github.com/krahul70248/VidSense-AI/actions/runs/49158405905) |
| **[Diksha Enterprises](https://github.com/krahul70248/Diksha-Enterprises)** | Mobile-first commerce, inventory, order management and idempotent checkout | [Live](https://diksha-enterprises.krahul70248.workers.dev/) · [Simulated request results](https://github.com/krahul70248/Diksha-Enterprises/blob/main/docs/load-test-results.json) |
| **[Decision Compass](https://github.com/krahul70248/Decision-Compass)** | Weighted decision scoring, sensitivity analysis, interactive graph and optional local AI | [Live](https://decision-compass.krahul70248.workers.dev/) · [Inference CI](https://github.com/krahul70248/Decision-Compass/actions/runs/48802634033) · [Latest fix](https://github.com/krahul70248/Decision-Compass/pull/1) |
| **Vigilens** — B.Tech. team capstone | Community reporting, evidence, voting and resolution tracking; Next.js/TypeScript/PostgreSQL | [Live](https://vigilens-inky.vercel.app/) · [Smoke-test notes](docs/vigilens/verification.md) |
| **[Edu CRM](https://github.com/krahul70248/edu-crm)** — educational adaptation | MERN CRM/ERP with authentication, search and pagination fixes; IDURAR upstream AGPL-3.0 retained | [32 mocked regression tests](https://github.com/krahul70248/edu-crm/actions/runs/48980650630) |

### Featured project: JAN-DRISHTI

[![JAN-DRISHTI public-build dashboard](docs/jan-drishti/dashboard.png)](https://jan-drishti-gules.vercel.app/)

The civic pilot helps trace a project to its source, compare financial records and identify missing evidence. A matching release hash establishes data integrity, not construction quality or government verification. The application repository is private; the [public walkthrough](docs/jan-drishti/README.md), [sample client](docs/jan-drishti/spending.mjs) and [offline tests](docs/jan-drishti/spending.test.mjs) are accessible. This is an independent pilot, not an official complaint submission service.

## Systems engineering · Low-level design

[Seat booking under contention](./systems/seat-booking/) · C++17

What happens when 32 threads request the same seat? This example covers mutual exclusion, expiring reservations and late confirmations, with a state diagram and runnable tests.

[Parking lot with concurrent gates](./systems/parking-lot/) · C++17

A bike occupies the last car bay. Which rate applies, and which bay becomes available on exit? Explore the allocation rules, UML diagrams and [three 32-thread tests](./systems/parking-lot/tests.cpp).

### Nine more C++17 design exercises

| Project | Design question |
| --- | --- |
| [Elevator](./systems/elevator/) | When should a moving car reverse direction? |
| [LRU cache](./systems/lru-cache/) | How can a read update recency without a scan? |
| [Rate limiter](./systems/rate-limiter/) | How do concurrent requests share a token budget? |
| [Expense sharing](./systems/expense-sharing/) | Who pays the extra paisa when shares are uneven? |
| [Logging](./systems/logging/) | Can a subscriber register another sink during dispatch? |
| [Thread pool](./systems/thread-pool/) | What happens to pending futures during shutdown? |
| [Message queue](./systems/message-queue/) | How can blocked producers and consumers exit cleanly? |
| [In-memory database](./systems/memory-db/) | How do rows and a secondary index stay consistent? |
| [Mini Redis](./systems/mini-redis/) | When should a local TCP store reclaim expired keys? |

Run [all 11 test suites](./systems/check.sh) from the repository root on Linux with GCC and GNU coreutils.

```sh
bash systems/check.sh
```

## Engineering evidence

| Scope | Reproducible result |
| --- | --- |
| Decision Compass (15 Dec 2026) | [PR #1](https://github.com/krahul70248/Decision-Compass/pull/1) prevents older asynchronous AI responses and timed-out workers from replacing newer reports. Seven provider regressions, Worker build, mocked server route checks, network and saved-state checks passed locally. Merged into the project’s main branch after [passing GitHub Actions CI](https://github.com/krahul70248/Decision-Compass/actions/runs/49608488415); production deployment pending. |
| AboutCode Container Inspector (15 Dec 2026) | [PR #67](https://github.com/aboutcode-org/container-inspector/pull/67): inspected the actual failing Azure CI log and applied the exact Ruff formatter correction in [the existing PR branch](https://github.com/krahul70248/container-inspector/commit/780f0b66f01894aab769c435fff809272df12ec5). Both focused nested-key tests passed using extracted source; Ruff and Ubuntu/macOS 15 hosted checks passed; macOS 14 was cancelled. The DCO check passed after sign-off; hosted CI is rerunning. |
| Azure SDK (15 Dec 2026) | [PR #50431](https://github.com/Azure/azure-sdk-for-python/pull/50431): diagnosed missing return/Rtype docstring fields from the failing Pylint log and [corrected them](https://github.com/krahul70248/azure-sdk-for-python/commit/36861095b675162acbea1aacea7b23b6920ba8c1). Four focused regression tests passed locally with isolated source; upstream CI is rerunning. |
| VidSense | [30 offline Python tests](https://github.com/krahul70248/VidSense-AI/actions/runs/48980718639) and [59 web/extension unit tests](https://github.com/krahul70248/VidSense-AI/actions/runs/48980718640) passed on prior tested revisions; [mobile build and emulator CI](https://github.com/krahul70248/VidSense-AI/actions/runs/48874752408) also passed. |
| Diksha Enterprises | [8,068 synthetic request assertions](https://github.com/krahul70248/Diksha-Enterprises/blob/main/docs/load-test-results.json), including 1,000 matching checkout retries and 1,000 unique orders. Not production customer traffic. |
| BizPilot AI | [100 synthetic business scenarios and 500 simulated tenant-isolation checks](https://github.com/krahul70248/BizPilot-AI/actions/runs/48806016337) passed. Payment settlement and independent security assessment remain separate launch gates. |
| Decision Compass | [Actual Qwen2.5-0.5B inference](https://github.com/krahul70248/Decision-Compass/actions/runs/48802634033) demonstrated on two comparisons in prior CI; browser inference remains device-dependent. |
| Edu CRM | [Authentication and request validation CI](https://github.com/krahul70248/edu-crm/actions/runs/48980650630) passed on mocked tests, not a live MongoDB test. |

Older test results refer to their linked runs, not a blanket certification of current production. The updated GitHub Pages portfolio was deployed and opened on 15 December 2026; [10 static checks and seven Chromium smoke tests](https://github.com/krahul70248/krahul70248.github.io/actions/runs/49613832459) passed, including six viewport widths from 320 to 1440px. Individual project deployments were not all rechecked in this update.

## Technical focus

| Area | Skills |
| --- | --- |
| Backend & data | Python, Node.js, REST APIs, SQL, SQLite, PostgreSQL, Workers/D1 |
| Applied AI | NLP, RAG, model inference, retrieval and evaluation |
| Product engineering | JavaScript, React, HTML/CSS, browser APIs, accessibility |
| Reliability | Git, CI, reproducible tests, input validation, privacy boundaries |
| Coursework | C/C++, Java, algorithms, Solidity, Foundry and Ethereum wallet integration |

## Open-source contributions

**Status checked 16 December 2026 (IST).** The engineering count excludes course assignments, personal repositories and fork-only branches. Three upstream PRs are independently merged; 49 engineering submissions across 17 external projects remain open (not accepted). Open submissions include AI-assisted patches with disclosed test scope; human review and maintainer approval remain separate.

### Merged upstream (3)

| Pull request | Contribution |
| --- | --- |
| [Aftercheck #16](https://github.com/imssurya/aftercheck/pull/16) | Telegram notifications, input validation and regression coverage |
| [Aftercheck #17](https://github.com/imssurya/aftercheck/pull/17) | Reject incomplete Sentry counts rather than report misleading monitoring data |
| [TharOS #5](https://github.com/tharushaudana/TharOS/pull/5) | Schedule parsing, month-end, leap-year and memory-safety regressions |

### Open upstream PRs (49)

| Upstream project | Submitted fixes | Review status |
| --- | --- | --- |
| [aboutcode-org/commoncode](https://github.com/aboutcode-org/commoncode) | [#116](https://github.com/aboutcode-org/commoncode/pull/116) — Preserve UTC offsets when converting fractional timestamps to epoch seconds<br>[#117](https://github.com/aboutcode-org/commoncode/pull/117) — Parse explicit UTC offsets emitted by time2tstamp<br>[#118](https://github.com/aboutcode-org/commoncode/pull/118) — Report missing plugin dependencies as Click usage errors | Open · hosted CI action required |
| [aboutcode-org/container-inspector](https://github.com/aboutcode-org/container-inspector) | [#67](https://github.com/aboutcode-org/container-inspector/pull/67) — Normalize container metadata keys inside nested lists<br>[#68](https://github.com/aboutcode-org/container-inspector/pull/68) — Handle null config sections when reading image metadata | Open · hosted CI action required |
| [aboutcode-org/debian-inspector](https://github.com/aboutcode-org/debian-inspector) | [#52](https://github.com/aboutcode-org/debian-inspector/pull/52) — Keep earlier Debian control field values when a value repeats<br>[#53](https://github.com/aboutcode-org/debian-inspector/pull/53) — Split Debian control paragraphs on CRLF and mixed line endings<br>[#54](https://github.com/aboutcode-org/debian-inspector/pull/54) — Keep file names, MD5 and SHA512 values in their correct fields | Open · hosted CI action required |
| [aboutcode-org/univers](https://github.com/aboutcode-org/univers) | [#245](https://github.com/aboutcode-org/univers/pull/245) — Validate calendar dates, clock fields and UTC offsets in datetime versions<br>[#246](https://github.com/aboutcode-org/univers/pull/246) — Keep NuGet hashes consistent with equality across build metadata<br>[#249](https://github.com/aboutcode-org/univers/pull/249) — Make DatetimeVersion and IntdotVersion usable as dictionary keys | Open · hosted CI action required |
| [Ajaxy/telegram-tt](https://github.com/Ajaxy/telegram-tt) | [#583](https://github.com/Ajaxy/telegram-tt/pull/583) — Image Colors: Fix black averages for tiny images and failed canvas fallback<br>[#584](https://github.com/Ajaxy/telegram-tt/pull/584) — Business Hours: Fix overnight and all-week schedules across time zones<br>[#585](https://github.com/Ajaxy/telegram-tt/pull/585) — Search: Fix crashes when pasting dates with non-breaking spaces | Open · preview approval pending |
| [Azure/azure-sdk-for-python](https://github.com/Azure/azure-sdk-for-python) | [#50430](https://github.com/Azure/azure-sdk-for-python/pull/50430) — [azure-core] Preserve the sign and microseconds in JSON duration encoding<br>[#50431](https://github.com/Azure/azure-sdk-for-python/pull/50431) — [azure-core] Isolate membership caches in shallow copies of CaseInsensitiveSet | Open · hosted CI action required |
| [deepseek-ai/DeepSeek-VL2](https://github.com/deepseek-ai/DeepSeek-VL2) | [#159](https://github.com/deepseek-ai/DeepSeek-VL2/pull/159) — Fix user role handling in the DeepSeekV2 prompt template<br>[#160](https://github.com/deepseek-ai/DeepSeek-VL2/pull/160) — Fix narrow image preview crashes and incorrect JPEG MIME type<br>[#161](https://github.com/deepseek-ai/DeepSeek-VL2/pull/161) — Truncate streamed responses at the earliest stop word<br>[#162](https://github.com/deepseek-ai/DeepSeek-VL2/pull/162) — Validate visual grounding boxes before rendering<br>[#163](https://github.com/deepseek-ai/DeepSeek-VL2/pull/163) — Propagate background generation failures to the streaming caller<br>[#164](https://github.com/deepseek-ai/DeepSeek-VL2/pull/164) — Fix web demo context trimming without discarding chat history<br>[#165](https://github.com/deepseek-ai/DeepSeek-VL2/pull/165) — Handle omitted images for text-only prompts and conversations | Open · maintainer review pending |
| [docker/docker-py](https://github.com/docker/docker-py) | [#3475](https://github.com/docker/docker-py/pull/3475) — Reject descending port ranges before expanding port bindings | Open · maintainer review pending |
| [ethereum/eth-utils](https://github.com/ethereum/eth-utils) | [#344](https://github.com/ethereum/eth-utils/pull/344) — Preserve the sign when humanizing negative durations<br>[#345](https://github.com/ethereum/eth-utils/pull/345) — Return False for malformed IPFS authorities rejected by urlparse<br>[#346](https://github.com/ethereum/eth-utils/pull/346) — Preserve positional ABI arguments when input names repeat or are omitted | Open · maintainer review pending |
| [google-research/google-research](https://github.com/google-research/google-research) | [#3539](https://github.com/google-research/google-research/pull/3539) — ROUGE: preserve explicit CRLF record delimiters<br>[#3540](https://github.com/google-research/google-research/pull/3540) — ROUGE-Lsum: decode byte inputs before sentence splitting<br>[#3541](https://github.com/google-research/google-research/pull/3541) — ROUGE: validate bootstrap arguments before collecting scores | Open · maintainer review pending |
| [google/python-fire](https://github.com/google/python-fire) | [#744](https://github.com/google/python-fire/pull/744) — Keep dictionary completions resolvable and include namedtuple fields<br>[#746](https://github.com/google/python-fire/pull/746) — Normalize CR and CRLF when formatting single-line values | Open · maintainer review pending |
| [google/quota-monitoring-solution](https://github.com/google/quota-monitoring-solution) | [#104](https://github.com/google/quota-monitoring-solution/pull/104) — docs: describe optional regional Maven Central mirror<br>[#105](https://github.com/google/quota-monitoring-solution/pull/105) — fix: validate quota alert threshold before scanning<br>[#106](https://github.com/google/quota-monitoring-solution/pull/106) — fix: show peak quota consumption in notification messages<br>[#107](https://github.com/google/quota-monitoring-solution/pull/107) — fix: isolate daily quota usage per time series<br>[#108](https://github.com/google/quota-monitoring-solution/pull/108) — fix: preserve distinct per-second quota identities<br>[#109](https://github.com/google/quota-monitoring-solution/pull/109) — Fix project listing pagination on empty response pages | Open · maintainer review pending |
| [huggingface/evaluate](https://github.com/huggingface/evaluate) | [#925](https://github.com/huggingface/evaluate/pull/925) — Keep radar plots finite when models tie on a metric | Open · maintainer review pending |
| [microsoft/knack](https://github.com/microsoft/knack) | [#320](https://github.com/microsoft/knack/pull/320) — Match literal section names in CLIConfig.items<br>[#321](https://github.com/microsoft/knack/pull/321) — Keep local config reads and writes consistent with trailing directory separators<br>[#322](https://github.com/microsoft/knack/pull/322) — Convert tuple members recursively in todict<br>[#323](https://github.com/microsoft/knack/pull/323) — Preserve newer configuration entries when removing options and sections<br>[#324](https://github.com/microsoft/knack/pull/324) — Avoid duplicate callbacks when registering a CLI event handler twice | Open · pipeline authorization may be needed |
| [openai/simple-evals](https://github.com/openai/simple-evals) | [#146](https://github.com/openai/simple-evals/pull/146) — Include printed SimpleQA metrics in saved evaluation results | Open · maintainer review pending |
| [openai/whisper](https://github.com/openai/whisper) | [#2951](https://github.com/openai/whisper/pull/2951) — Respect explicit highlight_words=False in SRT and VTT writers | Open · maintainer review pending |
| [python-distro/distro](https://github.com/python-distro/distro) | [#393](https://github.com/python-distro/distro/pull/393) — Skip whitespace-only release markers during distro detection<br>[#394](https://github.com/python-distro/distro/pull/394) — Write CLI output directly to stdout without mutating the library logger<br>[#395](https://github.com/python-distro/distro/pull/395) — Preserve valid os-release fields when another line has an unmatched quote | Open · maintainer review pending |

The 15 December contributor-check snapshot recorded Microsoft CLA on five PRs and AboutCode DCO on eight PRs. On 16 December, GitHub Actions reported `action_required` for runs on all 11 current AboutCode PRs and both Azure SDK PRs; no completed passing upstream workflow is inferred from that status. The new PRs' CLA/DCO state was not reverified. Review and merge decisions remain with maintainers. See each PR's description and latest checks for its precise test scope.

### Security engineering and open-source focus

- **Software supply chain:** [AboutCode package/version tooling](https://github.com/aboutcode-org/) — package metadata, dependency versions and data integrity. Eleven current PRs are open across CommonCode, Debian Inspector, Univers and Container Inspector.
- **Cloud and infrastructure reliability:** [Azure SDK #50431](https://github.com/Azure/azure-sdk-for-python/pull/50431) isolates shallow-copy membership caches while preserving the built-in set copy behavior; [Docker SDK #3475](https://github.com/docker/docker-py/pull/3475) validates descending port ranges. Both are submitted for review; not merged.
- **Defensive tooling, fork-only:** [PyPA pip-audit cache cleanup](https://github.com/krahul70248/pip-audit/tree/fix/cache-tempfile-cleanup) and [Qubes OS size validation](https://github.com/krahul70248/qubes-core-admin-client/tree/fix/volume-size-validation). On 16 December, [pip-audit regression coverage](https://github.com/krahul70248/pip-audit/commit/ab913e5b088801a68093430ea930c853d04d68e0) was expanded to empty-cache failures, replacement success and cleanup races: four baseline failures and six passing cases after the existing fix, in an isolated runner using the actual cache class and pip's vendored CacheControl with an unused-lock adapter. The test file compiles; full pytest and upstream CI were not run in this environment. [Earlier offline/mock evidence](docs/engineering-and-open-source-evidence.md). These branches are not upstream submissions, published security advisories or CVEs.

My goal is to understand and maintain a small number of relevant projects, prioritize feedback on existing PRs, and contribute only reviewed, tested changes with transparent AI disclosure. No GSoC selection, security-audit certification or upstream approval is claimed.

## Additional verified work in my forks

- [Aftercheck npm metric](https://github.com/krahul70248/aftercheck/tree/feature/npm-downloads-complete-days) and [GitHub metrics completeness](https://github.com/krahul70248/aftercheck/tree/fix/github-incomplete-metric-data) — fork-only review branches with local synthetic tests.
- [DeepSeek-VL2 helper integration](https://github.com/krahul70248/DeepSeek-VL2/commit/ccec9e66e848fccbcee7c6b6ef9996c7f33a3484) — [17 focused CI regressions](https://github.com/krahul70248/DeepSeek-VL2/actions/runs/48804476957); full GPU inference not tested.

### Recent reproducible bug fixes

The [detailed engineering evidence archive](docs/engineering-and-open-source-evidence.md) and [14 December profile snapshot](https://github.com/krahul70248/krahul70248/blob/a9027f57ddefd80ab9335c1734d810890e952fb0/README.md) preserve earlier commits, test counts, fork-only review branches, project verification reports and limitations. The snapshot is historical, not a current PR count.

## How I work

Small reviewable changes, a failing regression first, a focused fix, repeatable checks, and honest limitations. I use AI-assisted development and do not claim automated checks as human approvals, independent audits or production certification.

## Get in touch

[Email](mailto:krahul70249@gmail.com) · [LinkedIn](https://www.linkedin.com/in/rahul-kumar-k70249/) · [Portfolio](https://krahul70248.github.io/) · [Repositories](https://github.com/krahul70248?tab=repositories)
