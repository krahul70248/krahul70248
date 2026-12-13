# Rahul Kumar

**Software engineering · Applied AI · Open-source development**

B.Tech in Computer Science and Artificial Intelligence, **IIIT Lucknow (Class of 2027)** · Founder of **BizPilot AI**

I build and test software for business intelligence, learning, commerce, decision support and civic transparency. I focus on backend reliability, applied AI and accessible web interfaces, with reproducible tests. I'm open to software engineering roles and internships.

**[Download SDE résumé (PDF)](https://krahul70248.github.io/Rahul_Kumar_SDE_Resume_Updated.pdf)** · **[Live engineering portfolio](https://krahul70248.github.io/)** · [Recruiter brief](https://krahul70248.github.io/brief.html)

[LinkedIn](https://www.linkedin.com/in/rahul-kumar-k70249/) · [Email](mailto:krahul70249@gmail.com) · **[Business Analytics & Operations résumé (PDF)](https://krahul70248.github.io/Rahul_Kumar_Business_Operations_Resume.pdf)** · [GitHub contributions](https://github.com/krahul70248?tab=overview)

## Engineering at a glance

- **[3 independently merged upstream PRs](#merged-upstream-3)** — Aftercheck and TharOS.
- **[12 open upstream PRs](#open-upstream-prs-12)** — six Google and six DeepSeek submissions; maintainer review pending.
- **[29 tested fix commits across 28 review branches](#recent-reproducible-bug-fixes-12-december-2026)** — review-branch work, not 29 upstream merges.
- **[Live portfolio](https://krahul70248.github.io/)** — portfolio, both résumés and six project demos reachable over HTTPS; [deployment CI](https://github.com/krahul70248/krahul70248.github.io/actions/runs/49160397787).

[Selected projects](#selected-projects) · [Engineering evidence](#engineering-evidence) · [Technical focus](#technical-focus) · [Open-source contributions](#open-source-contributions) · [How I work](#how-i-work) · [Contact](#get-in-touch)

## Selected projects

Live products, source code and reproducible engineering evidence. Independent projects, team work and upstream adaptations are identified separately.

| Project / source | What it does | Demo & verification |
| --- | --- | --- |
| **[BizPilot AI](https://github.com/krahul70248/BizPilot-AI)** — founder | Inventory, sales analytics, cash-flow planning and evidence-based AI business scenarios (Workers/D1) | [Live](https://bizpilot-ai.krahul70248.workers.dev/) · [Source](https://github.com/krahul70248/BizPilot-AI/tree/main/v6) · [Verification](https://github.com/krahul70248/BizPilot-AI/blob/main/v6/docs/production-verification-2026-12-09.md) · [V6 CI](https://github.com/krahul70248/BizPilot-AI/actions/runs/49158430157) · [100 synthetic scenarios and 500 simulated tenant-isolation checks](https://github.com/krahul70248/BizPilot-AI/actions/runs/48806016337) |
| **[VidSense AI](https://github.com/krahul70248/VidSense-AI)** | Multilingual video Q&A, reading, speaking and spaced review across web and Chrome extension | [Live](https://vidsense-ai.krahul70248.workers.dev/) · [Offline CI](https://github.com/krahul70248/VidSense-AI/actions/runs/49158405905) · [30 Python tests](https://github.com/krahul70248/VidSense-AI/actions/runs/48980718639) · [59 web/extension unit tests](https://github.com/krahul70248/VidSense-AI/actions/runs/48980718640) |
| **[Diksha Enterprises](https://github.com/krahul70248/Diksha-Enterprises)** | Mobile-first commerce, owner inventory, order management and idempotent checkout (Workers/D1) | [Live](https://diksha-enterprises.krahul70248.workers.dev/) · [8,068 isolated request assertions](https://github.com/krahul70248/Diksha-Enterprises/blob/main/docs/load-test-results.json) · [Regression CI](https://github.com/krahul70248/Diksha-Enterprises/actions/runs/49158497371) |
| **[Decision Compass](https://github.com/krahul70248/Decision-Compass)** | Interactive decision graph, weighted scores, sensitivity analysis and optional local AI | [Live](https://decision-compass.krahul70248.workers.dev/) · [Inference CI](https://github.com/krahul70248/Decision-Compass/actions/runs/49158415387) · [Qwen2.5-0.5B inference on two comparisons](https://github.com/krahul70248/Decision-Compass/actions/runs/48802634033) |
| **[Edu CRM](https://github.com/krahul70248/edu-crm)** — educational adaptation | IDURAR-based MERN CRM/ERP with tested auth, search and pagination improvements; upstream AGPL-3.0 retained | [32 mocked regression tests](https://github.com/krahul70248/edu-crm/actions/runs/48980650630) |
| **Vigilens** — B.Tech Capstone | Team capstone: community reporting, evidence uploads, votes and issue tracking (Next.js/TypeScript/PostgreSQL) | [Live project](https://vigilens-inky.vercel.app/) · [Live UI smoke-check notes](docs/vigilens/verification.md) · [Fixture-tested load probe](docs/vigilens/local-load-test.mjs) |

**Availability and validation (14 December 2026, IST):** six project entry points, the portfolio homepage, recruiter brief and both résumé PDFs returned HTTPS 200. This is an availability check, not an end-to-end test of every feature. Linked CI and test results describe their individual scopes; synthetic or mocked tests are not production customer traffic, payment certification or an independent security audit.

### Featured project: JAN-DRISHTI — Civic transparency in Bihar

**How much was actually spent on the road to my village?** An approval letter gives one figure. To establish what was paid, you need a different record.

I built JAN-DRISHTI to help residents trace a project to its source, compare financial records and identify missing evidence. The public pilot keeps estimates, approvals and reported spending separate and directs citizens to official grievance channels.

[![JAN-DRISHTI homepage with village search and citizen services, captured from the local public build](docs/jan-drishti/dashboard.png)](https://jan-drishti-gules.vercel.app/)

**Engineering focus** · JavaScript modules, Node.js, SQLite and Vercel. The browser checks public records against release hashes. A matching hash confirms data integrity, not the quality or completion of construction.

[Live pilot](https://jan-drishti-gules.vercel.app/) · [Audit explorer](https://jan-drishti-gules.vercel.app/#audits) · [Public engineering case study](docs/jan-drishti/README.md) · [Sample client](docs/jan-drishti/spending.mjs) · [Offline regression tests](docs/jan-drishti/spending.test.mjs)

The application repository is private; the public walkthrough, sample client and demo are accessible without repository access. The pilot is independent of government and does not submit official complaints.

### Vigilens — Community Issue Management Platform

**B.Tech Capstone Project · IIIT Lucknow · December 2026**

I developed Vigilens with my college team to help communities report everyday problems, prioritize them collaboratively and track their resolution in one place. The project connects residents or students with community administrators through a structured, transparent workflow.

- **Community management:** configurable membership, invitations, approval workflows and community-level access controls.
- **Issue reporting:** descriptions, geolocation, photo/video evidence, severity voting and duplicate handling.
- **Resolution workflows:** administrator moderation, status history, progress tracking, feedback and reopening.
- **Full-stack architecture:** Next.js, React, TypeScript, Tailwind CSS, Prisma, PostgreSQL (Neon), Better Auth, Cloudinary, Leaflet and Vercel.

**[Explore Vigilens live](https://vigilens-inky.vercel.app/)** · Developed with my B.Tech project team under the guidance of Dr. Rahul Kumar Verma. [Engineering verification](docs/vigilens/verification.md) documents live UI smoke checks; a [local performance probe](docs/vigilens/local-load-test.mjs) was validated against a disposable HTTP fixture (30/30 responses successful). Original team source access and measured Vigilens application load-test results remain pending.

## Engineering evidence

**Latest portfolio verification (14 December 2026):**

- [Portfolio deployment](https://github.com/krahul70248/krahul70248.github.io/actions/runs/49160397787) and [QA](https://github.com/krahul70248/krahul70248.github.io/actions/runs/49160397831) passed. The public homepage, recruiter brief and both résumé PDFs returned HTTPS 200 and matched the tested files.
- [Profile evidence QA](https://github.com/krahul70248/krahul70248/actions/runs/49162502449) passed, including offline JAN-DRISHTI sample tests and relative-link checks.

**Verified main-branch improvements (12 December 2026):**

- [VidSense strict video URLs](https://github.com/krahul70248/VidSense-AI/commit/d08719ac4cf7426aec3e7b4f054b761ca0083b23) and [web/extension research retrieval](https://github.com/krahul70248/VidSense-AI/commit/42166c6d937375d5172fc9a94bab83e72240444b) — reject ambiguous video paths, handle malformed and duplicate research results, preserve whole-phrase matching and validate publication dates. 30 Python and 59 web/extension unit tests passed locally; [offline CI](https://github.com/krahul70248/VidSense-AI/actions/runs/48980718639) and [companion/browser CI](https://github.com/krahul70248/VidSense-AI/actions/runs/48980718640) passed.
- [Edu CRM session and reset handling](https://github.com/krahul70248/edu-crm/commit/e1e26d363dda2aea1da3a143420989ded9011af7) — scoped logout, validated account IDs and atomic reset-token consumption; 32 mocked tests passed locally and [in CI](https://github.com/krahul70248/edu-crm/actions/runs/48980650630).
- [BizPilot Python budget and SQLite setup](https://github.com/krahul70248/BizPilot-AI/commit/37d0414c046b494a8d246483dc378e0dab0101cd) — preserve fractional unit costs, reconcile rounded spending and close connections on setup failure; 10 local tests and [CI](https://github.com/krahul70248/BizPilot-AI/actions/runs/48980663232) passed. Legacy backend; not a production Worker deployment.
- [Decision Compass saved comparison resilience](https://github.com/krahul70248/Decision-Compass/commit/e0991945acaea69df174c454c0067b43b6b4f0f9) — reject reserved score identifiers and avoid replacing persisted data before removal; offline regression suite and [CI](https://github.com/krahul70248/Decision-Compass/actions/runs/48980639903) passed.

- [VidSense video and subtitle parsing](https://github.com/krahul70248/VidSense-AI/commit/97ea196281527ec744cfadee2e8dc29dfc2a9f7c) — reject ambiguous video IDs, return empty results for nonpositive limits, preserve valid WebVTT cue identifiers; 27/27 offline tests passed and [main CI passed](https://github.com/krahul70248/VidSense-AI/actions/runs/48979834256).
- [Edu CRM authentication](https://github.com/krahul70248/edu-crm/commit/9de6c9f588c00334e95a39d02fbb6ecfe99df94e) — validate Bearer credentials, handle missing account/password records and await authentication; all 27 request/auth regressions passed locally and [in main CI](https://github.com/krahul70248/edu-crm/actions/runs/48979859853).
- [BizPilot Python backend](https://github.com/krahul70248/BizPilot-AI/commit/a9592e37d0f5126f7cef198086f29a1571f0f51e) — correct budget rounding and close SQLite connections; all six API and one JS test passed locally; [backend CI](https://github.com/krahul70248/BizPilot-AI/actions/runs/48979847907) and v3–v6 checks passed. The Python fix is not a production Worker deployment.
- [Diksha inventory images](https://github.com/krahul70248/Diksha-Enterprises/commit/92e460462352ce36edf6610f203de714d72488fc) — reject malformed Base64 before inventory writes and return 404 for corrupt stored images; local store suite and [main CI](https://github.com/krahul70248/Diksha-Enterprises/actions/runs/48979870807) passed using test fixtures. Production inventory deployment is not verified.

- [Edu CRM request handling](https://github.com/krahul70248/edu-crm/commit/f3a96a31e794feb507178678f7ffb70a5939d74f) — literal search, correct URL encoding, bounded pagination, deleted-record filtering and invalid-query rejection; 23/23 dependency-free regression tests passed locally and [in CI](https://github.com/krahul70248/edu-crm/actions/runs/48978943287). Synthetic mocks, not a live MongoDB test.
- [Decision Compass network and API regression fixes](https://github.com/krahul70248/Decision-Compass/commit/290a839a6e3f29d902c8b52e2e18d033810e3d4d) — separate criterion/alternative identities in filtering, edge selection and focus; correct JSON media-type validation. Local regression suite passed; [current CI](https://github.com/krahul70248/Decision-Compass/actions/runs/48979258791).
- [VidSense offline and device-model fixes](https://github.com/krahul70248/VidSense-AI/commit/2de14030ba8730467058d3f89d16181cea95dce0) — bounded availability/cancellation and synchronized cache readiness; [offline CI](https://github.com/krahul70248/VidSense-AI/actions/runs/48874752282), [browser/extension CI](https://github.com/krahul70248/VidSense-AI/actions/runs/48874752196) and [Android/iOS build and emulator/simulator CI](https://github.com/krahul70248/VidSense-AI/actions/runs/48874752408) all passed. Not a signed store release or physical-device certification.
- [Portfolio QA](https://github.com/krahul70248/krahul70248.github.io/actions/runs/48873615755) — automated regression checks passed for links, local assets, PDF resume files, theme, filters and SEO metadata.

**Additional product validation**

- **Diksha Enterprises:** documented isolated simulation of 1,000 shoppers across 17 city/state scenarios; 8,068/8,068 request assertions passed, including 1,000 matching checkout retries and 1,000 unique orders. Tests use the Worker with an in-memory SQLite adapter, not production customers. [Store regression CI](https://github.com/krahul70248/Diksha-Enterprises/actions/runs/48802488747) now covers catalog, dashboard, checkout, mocked notifications, and invalid admin API inputs. [Checkout validation PR #1](https://github.com/krahul70248/Diksha-Enterprises/pull/1) and [idempotency-key PR #2](https://github.com/krahul70248/Diksha-Enterprises/pull/2) merged; [post-merge CI](https://github.com/krahul70248/Diksha-Enterprises/actions/runs/48825913327) passed. Payment processing and courier integration are not enabled, and catalog reference prices are illustrative.
- **BizPilot AI:** Workers, D1, Auth0 and consent-based Gemini integration. Controlled testing covered 27 signed-in navigation destinations and 100 synthetic scenarios. [Invoice validation fix](https://github.com/krahul70248/BizPilot-AI/pull/15) and [post-merge CI](https://github.com/krahul70248/BizPilot-AI/actions/runs/48765894243); [V6 decimal-budget regression CI](https://github.com/krahul70248/BizPilot-AI/actions/runs/48806016337) passed, including 100 synthetic business scenario checks and 500 simulated tenant isolation checks; payment settlement and independent security assessment remain separate launch gates.
- **VidSense AI:** JavaScript/Python learning workspace, PWA, Chrome extension and mobile release candidate. [Merged input validation](https://github.com/krahul70248/VidSense-AI/pull/25) and [browser/extension/mobile-web CI](https://github.com/krahul70248/VidSense-AI/actions/runs/48805664463). Six new backup and review-integrity regressions pass across web and extension; [extension package CI](https://github.com/krahul70248/VidSense-AI/actions/runs/48805664501).
- **Decision Compass:** deterministic scoring, accessible controls and CSV formula protection; CI ran actual Qwen2.5-0.5B inference on two comparisons. [API regression and inference CI](https://github.com/krahul70248/Decision-Compass/actions/runs/48802634033) passed after correcting invalid request and upstream error handling. The API fixes are deployed to the existing live Decision Compass site (version 13). Browser inference remains device-dependent, and generated commentary is separate from computed rankings.

## Technical focus

| Area | Technologies and interests |
| --- | --- |
| Applied AI | Python, NLP, RAG, Hugging Face, model inference, evaluation |
| Backend & data | Node.js, REST APIs, SQL, SQLite, PostgreSQL, Cloudflare Workers, D1, Auth0 |
| Product engineering | JavaScript, React, HTML/CSS, browser APIs, accessibility, local-first design |
| Web3 (coursework) | Solidity, Foundry, ethers.js, Ethereum wallet integration and regression testing |
| Reliability | Git, CI, regression tests, input validation, privacy boundaries, reproducible bug reports |

## Open-source contributions

Status verified on 14 December 2026 (IST). Independently merged contributions are separated from open upstream submissions and fork-only work.

### Merged upstream (3)

| Pull request | Contribution | Status |
| --- | --- | --- |
| [Aftercheck #16](https://github.com/imssurya/aftercheck/pull/16) | Telegram notification integration with input validation, escaping, token redaction and regression coverage | **Merged** |
| [Aftercheck #17](https://github.com/imssurya/aftercheck/pull/17) | Reject incomplete Sentry issue counts at pagination limit to prevent misleading monitoring results | **Merged**; CI passed |
| [TharOS #5](https://github.com/tharushaudana/TharOS/pull/5) | Regression coverage for schedule parsing, month-end and leap-year handling, and memory safety | **Merged** |

### Open upstream PRs (12)

All twelve submissions are open, with no merge conflicts reported at the latest check. They have **not** been merged; upstream maintainer review and approval are pending.

#### Google — [quota-monitoring-solution](https://github.com/google/quota-monitoring-solution)

| Pull request | Contribution | Review & test evidence |
| --- | --- | --- |
| [#104](https://github.com/google/quota-monitoring-solution/pull/104) | Document regional Maven Central mirror configuration for Java functions, with validation and rollback instructions | **Open**; CLA passed; [Maven effective-settings CI passed](https://github.com/krahul70248/quota-monitoring-solution/actions/runs/49160839585) |
| [#105](https://github.com/google/quota-monitoring-solution/pull/105) | Validate quota thresholds before scanning with Java regression tests and Terraform validation | **Open**; CLA passed; [Java 11 Maven CI passed](https://github.com/krahul70248/quota-monitoring-solution/actions/runs/48811028376); no live GCP scan |
| [#106](https://github.com/google/quota-monitoring-solution/pull/106) | Correct peak quota consumption in notifications | **Open**; CLA passed; [Java 11 Maven CI: 4/4 tests passed](https://github.com/krahul70248/quota-monitoring-solution/actions/runs/49160559312) · [Review update](https://github.com/google/quota-monitoring-solution/pull/106#issuecomment-7679912148) |
| [#107](https://github.com/google/quota-monitoring-solution/pull/107) | Isolate daily quota usage per time series | **Open**; CLA passed; [Targeted CI passed](https://github.com/krahul70248/quota-monitoring-solution/actions/runs/48811320248) |
| [#108](https://github.com/google/quota-monitoring-solution/pull/108) | Preserve distinct per-second quota identities | **Open**; CLA passed; [Targeted CI passed](https://github.com/krahul70248/quota-monitoring-solution/actions/runs/48822763540) |
| [#109](https://github.com/google/quota-monitoring-solution/pull/109) | Advance project-list pagination through empty pages and stop on a missing or empty token | **Open**; [Java 11 Maven: 5/5 tests passed; three baseline failures reproduced](https://github.com/krahul70248/quota-monitoring-solution/actions/runs/49163760701) · [Lint passed](https://github.com/krahul70248/quota-monitoring-solution/actions/runs/49163760608); no live GCP scan |

#### DeepSeek — [DeepSeek-VL2](https://github.com/deepseek-ai/DeepSeek-VL2)

| Pull request | Contribution | Review status |
| --- | --- | --- |
| [#159](https://github.com/deepseek-ai/DeepSeek-VL2/pull/159) | Fix DeepSeekV2 prompt formatting for registered user roles; add dependency-free regression tests | **Open**; review pending |
| [#160](https://github.com/deepseek-ai/DeepSeek-VL2/pull/160) | Fix extreme-aspect-ratio image preview crashes and JPEG data URI MIME type; add Pillow regression tests | **Open**; review pending |
| [#161](https://github.com/deepseek-ai/DeepSeek-VL2/pull/161) | Correct streamed response truncation at the earliest stop marker, with regression tests | **Open**; review pending |
| [#162](https://github.com/deepseek-ai/DeepSeek-VL2/pull/162) | Validate visual grounding rectangles; eight focused regression tests passed in latest offline verification | **Open**; review pending; full inference pending |
| [#163](https://github.com/deepseek-ai/DeepSeek-VL2/pull/163) | Propagate generation-thread errors so streaming can terminate; four focused tests passed with the pinned streamer | **Open**; review pending; full GPU/model testing pending |
| [#164](https://github.com/deepseek-ai/DeepSeek-VL2/pull/164) | Bound model conversation context without discarding displayed history; handle oversized and unpaired prompts | **Open**; [5/5 offline regressions and compilation passed](https://github.com/krahul70248/DeepSeek-VL2/actions/runs/49163689945); full model inference pending |

**Review and test evidence (14 December 2026, IST):** [DeepSeek review update](https://github.com/deepseek-ai/DeepSeek-VL2/pull/163#issuecomment-7679877454) reports 25 focused offline regressions across #159–#163 (3, 6, 4, 8 and 4 tests respectively). The new #164 adds five focused tests. Full GPU/model inference was not tested. Google checks were run in the fork; live GCP integration was not tested. Review requests are not approvals.

The externally owned pinned repositories are projects I have contributed to, not projects I own. The contributions in the table are upstream pull requests, not claims of ownership of the original projects. The contributions disclose AI assistance and describe their actual validation.

## Additional verified work in my forks

- [Aftercheck npm download metric](https://github.com/krahul70248/aftercheck/tree/feature/npm-downloads-complete-days) — implements [upstream issue #1](https://github.com/imssurya/aftercheck/issues/1) with disjoint complete UTC dates, scoped package support and strict response validation; full lint/typecheck/build and 290 tests passed with synthetic fixtures. Fork review branch only; upstream PR creation unavailable due to permissions.
- [Aftercheck GitHub metrics completeness](https://github.com/krahul70248/aftercheck/tree/fix/github-incomplete-metric-data) — reject truncated CI/commit pages and incomplete issue searches rather than report misleading monitoring metrics; full lint/typecheck/build and 281 tests passed; fork review branch only, no upstream PR.

- [DeepSeek-VL2 helper integration](https://github.com/krahul70248/DeepSeek-VL2/commit/ccec9e66e848fccbcee7c6b6ef9996c7f33a3484) — integrated four submitted helper fixes plus stop-criteria isolation and HTML attribute escaping in my fork; [17 regression tests in CI](https://github.com/krahul70248/DeepSeek-VL2/actions/runs/48804476957) passed. Upstream PRs remain open; full model inference was not tested.
- [Aftercheck date validation](https://github.com/krahul70248/aftercheck/commit/a8113eac8788eee0758ea8376a25a5088fb6cb85) — reject impossible dates and unsafe duration sizes; full local lint, typecheck, build and 271/271 tests passed on the current fork source; hosted CI run not available.
- [TharOS environment handling](https://github.com/krahul70248/TharOS/commit/51d5d0b3f9b4639e0dc5f934502f0d6343b1645c) — environment-only configuration and explicit overrides; [Windows core CI](https://github.com/krahul70248/TharOS/actions/runs/48802857416) passed.

- [Aftercheck HTTP response handling and redaction](https://github.com/krahul70248/aftercheck/pull/1) — merged in my fork; 271 local tests passed.
- [Google quota CSV validation](https://github.com/krahul70248/quota-monitoring-solution/pull/1) — merged in my fork only; [Java 11 Maven verify](https://github.com/krahul70248/quota-monitoring-solution/actions/runs/48764952765) passed. Live BigQuery integration not tested.
- [Google daily quota isolation](https://github.com/krahul70248/quota-monitoring-solution/tree/fix/daily-quota-isolation) — isolated Java regression reproduced cross-metric usage contamination and passed after correction; full Maven/Cloud integration pending.

## Recent reproducible bug fixes (12 December 2026)

Twenty-eight verified review branches containing twenty-nine tested fix commits, with focused source changes, regression checks and transparent AI assistance. **These were prepared as review-branch commits, not upstream merges.** The two Decision Compass fixes and the VidSense, Edu CRM, BizPilot Python backend and Diksha inventory fixes have now been integrated into their respective main branches and are linked above. Deployment status is tracked separately.

| Project | Defect addressed | Validation |
| --- | --- | --- |
| [Google Python Fire](https://github.com/krahul70248/python-fire/commit/f974e21dbcb1a0d89e0c5e2f629e8df371f2a115) | Preserve Unicode spelling of bare values and distinct dictionary keys | 275 local tests passed (Python 3.12) |
| [Telegram Web A](https://github.com/krahul70248/telegram-tt/commit/a569c9011bf7c5126db2cddc421b122fab7ebd0b) | Compare own enumerable object keys before recursive state equality | 36 focused assertions, changed-file lint and typecheck passed; full-project check blocked by heap limit |
| [Summer of Bitcoin blog](https://github.com/krahul70248/summerofbitcoin.github.io/commit/b76c380cb81da8ac71abb09908b2009ec65553b3) | Fix double-slash post and featured navigation URLs | 6 template/URL checks passed; full Jekyll build not run |
| [Aftercheck](https://github.com/krahul70248/aftercheck/commit/d7578a46765ba5be24bf024de0d7ef32a3fb078a) | Reject non-finite/overflowed metrics and avoid inherited expression identifiers | Full local lint, typecheck, build and 276 tests passed |
| [VidSense AI](https://github.com/krahul70248/VidSense-AI/commit/97ea196281527ec744cfadee2e8dc29dfc2a9f7c) | Preserve valid WebVTT cue identifiers, respect zero/negative retrieval limits, reject ambiguous video URLs | 27 isolated Python tests passed; compilation passed |
| [Decision Compass](https://github.com/krahul70248/Decision-Compass/commit/3307cd86175033f9b2dcb3778ef6867f11c71fc4) | Enforce JSON media type accurately, including valid case-insensitive types | Offline Worker/advisor/saved-state regressions passed using mocks |
| [Diksha Enterprises](https://github.com/krahul70248/Diksha-Enterprises/commit/92e460462352ce36edf6610f203de714d72488fc) | Reject malformed Base64 images before saving inventory and return 404 for invalid stored images | Full local test command passed, including 9 checkout/inventory regressions |
| [Google Python Fire](https://github.com/krahul70248/python-fire/commit/a3b0707060afa3aa3baec053a7c7cd572433bdd5) | Prevent empty leading wraps and handle narrow/exact-fit truncation | 276 local tests and 4 subtests passed |
| [Google Python Fire](https://github.com/krahul70248/python-fire/commit/462b93423ce9111bb762c71972b296f45077b0a8) | Fall back to original text for unhashable literal input | 274 local tests and 4 subtests passed |
| [Telegram Web A](https://github.com/krahul70248/telegram-tt/commit/8b5c8836e6f64a9950fdcc52c794df82dfe98318) | Compare sparse array membership symmetrically | 20 new focused checks plus 36 previous assertions; targeted lint/typecheck passed |
| [DeepSeek-VL2](https://github.com/krahul70248/DeepSeek-VL2/commit/184d25fd59ddf2253eee5ad74be07b5539d34e2c) | Correct conversation defaults, missing separator and independent role copies | 19 isolated helper tests passed; no model weights or GPU inference |
| [TharOS](https://github.com/krahul70248/TharOS/commit/4cd564960a176cf8684cb6289e35113e419bc5df) | Keep recurring reminder seconds, memory within length budget and link escaping intact | 5 core tests and Python compilation passed; no live bot restart |
| [Edu CRM](https://github.com/krahul70248/edu-crm/commit/9ad022b97101be861a17a97a562b357dd0ae913e) | Validate Bearer headers and safely handle absent account/password records during recovery and login | 9 mocked authentication tests passed; no live database or email calls |
| [Google Cloud Quota Monitoring](https://github.com/krahul70248/quota-monitoring-solution/commit/797d912addd194225d6f1c9a04cff5780cfe94b1) | Validate quoted commas, escaped quotes and duplicates in alert CSV records | 12 standalone Java checks passed; full Maven/cloud integration not run |
| [BizPilot AI](https://github.com/krahul70248/BizPilot-AI/commit/a9592e37d0f5126f7cef198086f29a1571f0f51e) | Prevent overspending of fractional-paise budgets and explicitly close SQLite connections | 6 API/analytics tests plus frontend checks passed; temporary database and mocked AI |
| [Aftercheck](https://github.com/krahul70248/aftercheck/commit/8101a6f348e4ea3b508faf70cf090ac8c0f3174c) | Keep invalid date, cyclic YAML and non-file paths from stopping list; prevent .yaml ID collisions and concurrent creation errors | Full lint, typecheck, build and 274 tests passed |
| [Decision Compass](https://github.com/krahul70248/Decision-Compass/commit/18a1e52286902d22430f36620c5668bbb9883daa) | Separate overlapping criterion and alternative identities in network filtering, edges and focus | Offline saved-state, network, server contract and advisor regression checks passed |
| [DeepSeek-VL2](https://github.com/krahul70248/DeepSeek-VL2/commit/d64d976c7b3f960b70dfbe5baf6401a2d7f38fac) | Match complete visual-grounding pairs and composite transparent images for JPEG previews | 22 helper tests and compilation passed; no GPU inference |
| [Google Python Fire](https://github.com/krahul70248/python-fire/commit/b3ee79304c10bbde7d4861d43f5144b7aa96c14a) | Retain positional-only defaults for mixed and built-in callable signatures | 276 local tests passed (Python 3.12) |
| [psutil (Linux monitoring)](https://github.com/krahul70248/psutil/commit/6a276c7acae49c7fe0ad41116b80200cc9f42ae1) | Normalize coretemp paths and thermal threshold units; isolate bad fan samples and gracefully handle missing battery sysfs. | 16 focused tests passed, 2 skipped; C extension built; personal review only under upstream AI policy. |
| [Holidays](https://github.com/krahul70248/holidays/commit/f0da175b49d7bff33a19e2b1739e7c1f27795edf) | Escape iCalendar TEXT delimiters and newlines; use four-digit early years. | 184 focused and related tests passed. |
| [Qubes OS admin client](https://github.com/krahul70248/qubes-core-admin-client/commit/fda056760213826f45eb9bfc8aad88d4b7e8c9ff) | Validate malformed/negative volume sizes and reject invalid CLI resize before API call. | 14 focused mocked unit/CLI tests passed; 9 wider-suite environment errors from missing `column`; no live VM or storage operation. |
| [Qubes OS admin client](https://github.com/krahul70248/qubes-core-admin-client/commit/7874732ff483f8176b3739fca3386ae7823ccace) | Keep explicit empty note arguments from invoking the editor; handle missing/invalid import files and editor failures. | 14 mocked notes CLI tests passed; no real VM or notes operations. |
| [Holidays](https://github.com/krahul70248/holidays/commit/6673540719ad3691e26ebb7cc1a3e631f905c5ac) | Respect explicit None in dictionary-style holiday removal without changing omitted-default behavior. | 218 isolated calendar/base/utility/export tests passed. |
| [Google YAPF](https://github.com/krahul70248/yapf/commit/6e0bcb03891030c4ac57f9ba9f87d4c167d7a5ac) | Prevent recursive exclude matching from dropping unrelated directories with a shared prefix. | 612 local formatter tests passed. |
| [Python distro (Linux)](https://github.com/krahul70248/distro/commit/3c0dbb98d34483995fc3cc627cd236530491a3fa) | Preserve the normal distro name when pretty name sources are unavailable and join version without leading whitespace. | 290 local tests passed. |
| [PyPA pip-audit (defensive tooling)](https://github.com/krahul70248/pip-audit/commit/d373f47eb13c64d054a1a65b773f44b07a8c464f) | Clean up temporary cache files after failed writes without replacing the previous entry. | 29 focused offline cache, utility and format tests passed; no live vulnerability-service calls. |
| [AboutCode commoncode](https://github.com/krahul70248/commoncode/commit/64044e4abcd24f09f0ff3f135575083650ffe924) | Correct ordinary file-selection mapping assignment, empty pattern-message handling and leading-zero path matching. | 89 local fileset, ignore and path tests passed; synthetic fixtures. |
| [Telegram Web A](https://github.com/krahul70248/telegram-tt/commit/d3c6085b853ed39ee272d591d1b691c09071e0aa) | Reject zero calendar months and invalid explicitly supplied years in date search. | 12 focused regression tests, changed-file lint and strict TypeScript passed; full test configuration missing setup file, broader typecheck exceeded heap limit. |

[Engineering evidence archive](docs/engineering-and-open-source-evidence.md) · [Historical README](https://github.com/krahul70248/krahul70248/blob/709d69f1fb28e3de60dd11fbd24a5cce733e7d5a/README.md) · [Solidity coursework CI](https://github.com/krahul70248/Block_Chain/actions/runs/48777759840)

## How I work

I prefer small, reviewable changes backed by reproducible examples and regression tests. I use AI assistance where useful, verify results, document limitations and welcome constructive review.

Recent Web3 engineering work (AI-assisted, merged in my coursework repository): [uint256 wallet input validation](https://github.com/krahul70248/Block_Chain/pull/2) and [network/deployment checks](https://github.com/krahul70248/Block_Chain/pull/3). [CI](https://github.com/krahul70248/Block_Chain/actions/runs/48776359596) passed Solidity tests, 19 frontend unit tests, lint and production build. Live wallet testing is pending; this is not an audited production financial application.

Additional learning projects: [Blockchain coursework](https://github.com/krahul70248/Block_Chain) ([Solidity CI: 4 tests, 256 fuzz inputs](https://github.com/krahul70248/Block_Chain/actions/runs/48768485971)) · [Blockchain](https://github.com/krahul70248/Blockchain) ([wallet and storage CI](https://github.com/krahul70248/Blockchain/actions/runs/48804634303)) · [Edu CRM exploration](https://github.com/krahul70248/edu-crm) ([authentication and query regression CI](https://github.com/krahul70248/edu-crm/actions/runs/48978943287); upstream ownership and licensing retained).

## Get in touch

Interested in building reliable AI products, developer tools and practical software with thoughtful teams.

[Email: krahul70249@gmail.com](mailto:krahul70249@gmail.com) · [Connect on LinkedIn](https://www.linkedin.com/in/rahul-kumar-k70249/) · [Browse my repositories](https://github.com/krahul70248?tab=repositories)

### Independent portfolio hosting

All four public entry URLs are hosted on Cloudflare Workers and linked to their GitHub repositories. BizPilot uses its existing independent authenticated deployment; VidSense serves its local-mode web workspace; Decision Compass serves its scoring and optional advice Worker; Diksha's public gateway preserves the original live database and protected owner dashboard. My [engineering portfolio](https://krahul70248.github.io/) is published through GitHub Pages (Actions deployment); the [alternate portfolio copy](https://rahul-kumar-engineering-portfolio.rahul-kumar-5568.chatgpt.site/) and original Sites URLs remain available. Hosting smoke tests do not imply Google indexing, full payment/courier activation, or every optional AI feature.
