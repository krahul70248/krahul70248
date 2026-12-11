import assert from 'node:assert/strict';
import { pipeline,env } from '@huggingface/transformers';
import {createFreeGenerator,generateAdvice,MODEL} from '../public/free-model.js';
env.allowLocalModels=false;
const generator=await createFreeGenerator(pipeline,'cpu');
const answer=await generateAdvice(generator,'Option A has weighted score 9/10. Option B has weighted score 6/10. Option A is the calculated leader. Explain why A is the leader and include both scores in one short sentence.');
assert(answer.trim().length>10);

console.log('REAL INFERENCE COMPLETE:',MODEL);
console.log('Generated text:',answer);
assert(/\bA\b/i.test(answer)&&/9/.test(answer)&&/6/.test(answer),'Model must mention the leading option and supplied scores');
await generator.dispose?.();
