// Vigilens local-only HTTP load probe (Node.js 20+).
// Start an isolated Vigilens instance first; never use the live production URL.
import { performance } from 'node:perf_hooks';
const base = new URL(process.env.VIGILENS_BASE_URL || 'http://127.0.0.1:3000/');
if (!['localhost','127.0.0.1','[::1]'].includes(base.hostname) ||
    !['http:','https:'].includes(base.protocol) || base.username || base.password) {
  throw new Error('Only an isolated loopback instance is permitted.');
}
function positive(name, fallback, cap) {
  const n=Number(process.env[name] || fallback);
  if (!Number.isInteger(n)||n<1||n>cap) throw new Error(name+' must be 1–'+cap);
  return n;
}
const requests=positive('REQUESTS',100,1000);
const concurrency=positive('CONCURRENCY',5,20);
const route=process.env.TEST_ROUTE || '/';
const url=new URL(route,base);
if (url.origin!==base.origin) throw new Error('Route must stay on the local instance.');
let next=0;
const results=[];
const start=performance.now();
async function worker(){
  while (next<requests){
    next++;
    const t=performance.now();
    try {
      const r=await fetch(url,{redirect:'manual',signal:AbortSignal.timeout(10000)});
      await r.arrayBuffer();
      results.push({status:r.status,ms:performance.now()-t});
    } catch(e){results.push({status:0,ms:performance.now()-t,error:e.name});}
  }
}
await Promise.all(Array.from({length:Math.min(concurrency,requests)},worker));
const elapsed=(performance.now()-start)/1000;
const latencies=results.map(x=>x.ms).sort((a,b)=>a-b);
const p=q=>Math.round(latencies[Math.ceil(q*latencies.length)-1]*100)/100;
const errors=results.filter(x=>x.status<200||x.status>=300).length;
const statusCounts={};
for(const r of results) statusCounts[r.status]=(statusCounts[r.status]||0)+1;
console.log(JSON.stringify({target:url.href,requests:results.length,concurrency,errors,statusCounts,
  elapsedSeconds:+elapsed.toFixed(3),requestsPerSecond:+(requests/elapsed).toFixed(2),
  medianMs:p(.5),p95Ms:p(.95),p99Ms:p(.99),maxMs:p(1)},null,2));
if(errors)process.exitCode=1;
