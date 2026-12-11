# Decision Compass
Browser-local weighted decision analysis, interactive projected 3D network, sensitivity testing, CSV export and optional generative AI.
## Run and test
Requires Node.js 20+. No dependencies.
```sh
node scripts/build.mjs
node scripts/test.mjs
```
The build produces the Sites Worker in dist/server/index.js. The free calculated report needs no account. The on-device language-model option requires a supported browser and device. Optional OpenAI API access requires a user-provided credential and may incur charges; never commit API keys.

Created by Rahul Kumar, Founder and Creator of Decision Compass.

## Public deployment
https://decision-compass-9wa83w.rahul-kumar-5568.chatgpt.site

This source is hosted on the dedicated decision-compass branch; the profile repository main branch is unchanged. The hosting manifest contains a placeholder for your own deployment target. Tests use mocked provider responses; real inference requires a compatible local model or a valid API credential.

Regression coverage: `node scripts/advisor-regression.mjs` verifies AI commentary and mathematical report remain bound to the original input snapshot even if scores change while inference runs.
