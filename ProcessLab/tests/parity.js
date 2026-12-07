// Compare exact browser and native scheduling results for seeded random workloads.
// Usage: node tests/parity.js ./build/processlab
const fs=require('fs'),path=require('path'),vm=require('vm'),cp=require('child_process');
const html=fs.readFileSync(path.join(__dirname,'../dashboard.html'),'utf8');
const context={module:{exports:{}}};vm.runInNewContext(html.match(/<script>([\s\S]*?)<\/script>/)[1],context);
const {simulate}=context.module.exports;
let seed=42;const rand=n=>{seed=(Math.imul(seed,1664525)+1013904223)>>>0;return seed%n};let count=0;
for(let k=0;k<30;k++){const p=Array.from({length:1+rand(10)},(_,i)=>({id:'P'+(i+1),arrival:rand(25),burst:1+rand(20),priority:rand(5)}));const q=1+rand(8);for(const policy of ['FCFS','SJF','SRTF','RR','Priority']){const input=p.length+'\n'+p.map(x=>[x.id,x.arrival,x.burst,x.priority].join(' ')).join('\n')+'\n';const out=cp.execFileSync(process.argv[2]||'./build/processlab',[policy,String(q)],{input,encoding:'utf8'});const r=simulate(p,policy,q);const actual=out.trim().split('\n');const expected=[`${policy} | makespan ${r.makespan}`,...r.timeline.map(x=>`${x.start}-${x.end}: ${x.id}`),'ID Completion Waiting Turnaround Response',...r.metrics.map(m=>[m.id,m.completion,m.waiting,m.turnaround,m.response].join(' '))];if(actual.slice(0,expected.length).join('\n')!==expected.join('\n'))throw Error('Parity failure '+policy);count++}}
console.log(`${count} native/browser workload comparisons passed`);
