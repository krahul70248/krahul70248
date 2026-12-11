# Rahul Kumar

**Computer Science & Artificial Intelligence · IIIT Lucknow**

I build useful AI-enabled software, from private business workspaces to multilingual learning tools and interactive decision systems. I am especially interested in backend engineering, applied AI, developer tools and systems that can be tested, understood and improved.

**Open to software engineering, AI/ML, Web3 and open-source internship opportunities.**

[LinkedIn](https://www.linkedin.com/in/rahul-kumar-k70249/) · [GitHub contributions](https://github.com/krahul70248?tab=overview) · [Selected projects](#selected-projects) · [Open-source work](#open-source-contributions)

## Selected projects

| Project | What it does | Explore |
| --- | --- | --- |
| **VidSense AI** | Privacy-first multilingual learning: video and text study, speaking practice, recall and knowledge discovery. | [Live](https://vidsense-ai-learning-rahul.rahul-kumar-5568.chatgpt.site/) · [Source](https://github.com/krahul70248/VidSense-AI) |
| **BizPilot AI** | Business operations, inventory, sales analytics, scenarios and optional AI-assisted planning. | [Live](https://bizpilot-ai.krahul70248.workers.dev/) · [Source](https://github.com/krahul70248/BizPilot-AI/tree/main/v6) · [Verification](https://github.com/krahul70248/BizPilot-AI/blob/main/v6/docs/production-verification-2026-12-09.md) |
| **Decision Compass** | 3D decision graph, weighted comparison, sensitivity analysis, local data and free open-weight AI commentary. | [Live](https://decision-compass-9wa83w.rahul-kumar-5568.chatgpt.site) · [Dedicated source repository](https://github.com/krahul70248/Decision-Compass) · [Real inference CI](https://github.com/krahul70248/Decision-Compass/actions/runs/48767889317) |

### Engineering evidence

- **Decision Compass:** deterministic scoring and sensitivity engine, accessible controls, CSV export with spreadsheet-formula protection, and an optional browser-local Qwen model. GitHub Actions executed actual Qwen2.5-0.5B inference on two comparisons with changing leaders and checked that the response mentioned the supplied scores. This does not validate every generated explanation. Browser inference remains device-dependent; AI commentary is distinct from computed results.
- **BizPilot AI:** Cloudflare Workers, D1, Auth0, business-scoped data and consent-based Gemini integration. Documented controlled testing includes 27 signed-in navigation destinations, 100 synthetic business scenarios and local data recovery tests. This is not independent production-scale validation; payment settlement and external security assessment remain separate launch gates.
- **VidSense AI:** JavaScript/Python learning workspace with optional local AI and transcript-grounded tutoring, PWA and Chrome extension, and native mobile release candidate. [Contribution guide](https://github.com/krahul70248/VidSense-AI/blob/main/CONTRIBUTING.md) · [Offline regression CI](https://github.com/krahul70248/VidSense-AI/actions/runs/48625109547).
- **Recent reliability work (merged in my repositories):** [VidSense AI input validation](https://github.com/krahul70248/VidSense-AI/pull/25) prevents blank questions and subtitle evidence from consuming AI quota; [offline regression CI](https://github.com/krahul70248/VidSense-AI/actions/runs/48764644513) and [browser/extension/mobile CI](https://github.com/krahul70248/VidSense-AI/actions/runs/48764644529) passed after merge. [Google quota-monitoring CSV validation](https://github.com/krahul70248/quota-monitoring-solution/pull/1) prevents malformed-row crashes, replaces an obsolete cloud-dependent test with offline formatter coverage and removes a duplicate Maven dependency; [Java 11 Maven verify](https://github.com/krahul70248/quota-monitoring-solution/actions/runs/48764952765) passed all eight tests and built the JAR. Merged in my fork only, not upstream Google; live BigQuery integration not tested.

- **BizPilot invoice extraction:** [Merged validation fix](https://github.com/krahul70248/BizPilot-AI/pull/15) rejects impossible dates and out-of-range extracted amounts without replacing unknown values with guesses. [Full post-merge v6 CI](https://github.com/krahul70248/BizPilot-AI/actions/runs/48765894243) and [responsive browser CI](https://github.com/krahul70248/BizPilot-AI/actions/runs/48765894234) passed; production Cloudflare deployment confirmed, [backend readiness](https://bizpilot-ai.krahul70248.workers.dev/api/health) returned OK. Provider regression tests used mocks.

## Technical focus

| Area | Technologies and interests |
| --- | --- |
| Applied AI | Python, NLP, RAG, Hugging Face, model inference, evaluation |
| Backend & data | Node.js, REST APIs, SQL, Cloudflare Workers, D1, Auth0 |
| Product engineering | JavaScript, HTML/CSS, browser APIs, accessibility, local-first design |
| Web3 (coursework) | Solidity, Foundry, ethers.js, Ethereum wallet integration and regression testing |
| Reliability | Git, CI, regression tests, input validation, privacy boundaries, reproducible bug reports |

## Open-source contributions

**Verified merged PRs:** Telegram notifications in aftercheck and regression/memory-safety coverage in TharOS. Open and draft submissions are not merged achievements.

| Upstream project | Contribution | Status |
| --- | --- | --- |
| [aftercheck](https://github.com/imssurya/aftercheck/pull/16) | Telegram notification integration with input validation, escaping, token redaction and regression coverage | Merged |
| [TharOS](https://github.com/tharushaudana/TharOS/pull/5) | Regression coverage for schedule parsing, month-end and leap-year handling, and memory safety | Merged |
| [Google quota-monitoring-solution](https://github.com/google/quota-monitoring-solution/pull/104) | Document regional Maven Central mirror configuration for Java functions, with validation and rollback instructions | Open for review |
| [Google quota-monitoring-solution #105](https://github.com/google/quota-monitoring-solution/pull/105) | Validate quota thresholds before scanning with Java regression tests and Terraform validation | Ready for review upstream; CLA and maintainer checks pending; [Java 11 Maven CI passed](https://github.com/krahul70248/quota-monitoring-solution/actions/runs/48766162340); no live GCP scan |
| [DeepSeek-VL2 #159](https://github.com/deepseek-ai/DeepSeek-VL2/pull/159) | Fix DeepSeekV2 prompt formatting for registered user roles; add dependency-free regression tests | Open for review |
| [DeepSeek-VL2 #160](https://github.com/deepseek-ai/DeepSeek-VL2/pull/160) | Fix extreme-aspect-ratio image preview crashes and JPEG data URI MIME type; add Pillow regression tests | Open for review |
| [DeepSeek-VL2 #161](https://github.com/deepseek-ai/DeepSeek-VL2/pull/161) | Correct streamed response truncation at the earliest stop marker, with regression tests | Open for review |
| [DeepSeek-VL2 #162](https://github.com/deepseek-ai/DeepSeek-VL2/pull/162) | Validate visual grounding rectangles; five focused regression tests passed | Open for review; full inference pending |

The externally owned pinned repositories are projects I have contributed to, not projects I own. The contributions in the table are upstream pull requests, not claims of ownership of the original projects. The contributions disclose AI assistance and describe their actual validation.


## How I work

I prefer small, reviewable changes backed by reproducible examples and regression tests. I use AI assistance where useful, verify results, document limitations and welcome constructive review.

Recent Web3 engineering work (AI-assisted, merged in my coursework repository): [uint256 wallet input validation](https://github.com/krahul70248/Block_Chain/pull/2) and [network/deployment checks](https://github.com/krahul70248/Block_Chain/pull/3). [CI](https://github.com/krahul70248/Block_Chain/actions/runs/48776359596) passed Solidity tests, 19 frontend unit tests, lint and production build. Live wallet testing is pending; this is not an audited production financial application.

Additional learning projects: [Blockchain coursework](https://github.com/krahul70248/Block_Chain) ([Solidity CI: 4 tests, 256 fuzz inputs](https://github.com/krahul70248/Block_Chain/actions/runs/48768485971)) · [Blockchain](https://github.com/krahul70248/Blockchain) · [Edu CRM exploration](https://github.com/krahul70248/edu-crm) (upstream ownership and licensing retained).

## Get in touch

Interested in building reliable AI products, developer tools and practical software with thoughtful teams.

[Connect on LinkedIn](https://www.linkedin.com/in/rahul-kumar-k70249/) · [Browse my repositories](https://github.com/krahul70248?tab=repositories)
