// Own check for Erdos #455 (Node.js, written from the definition, not from the repository code).
// Q(k) = least last term of k primes q1<...<qk with nondecreasing gaps. Forward DP over primes up to X:
// for each prime q and each length, keep only the smallest feasible last gap (a smaller last gap never hurts).
// best[j] = smallest last gap of a chain of the current length ending at prime index j (Infinity if none).
// Next length: chain ending at q_i extends to q_m (m>i) iff q_m - q_i >= best[i]; the new last gap is q_m - q_i,
// minimised by the largest admissible q_i. Sweep m upward with a pointer over candidates sorted by q_i + best[i]
// (i.e. the earliest q_m each chain can reach); since admissible i only accumulate, keep the max q_i seen.
// Usage: node q455.js X table.tsv  -> compares Q(k) for every k with Q(k) <= X.
const X = +process.argv[2]; const fs = require('fs');
const sieve = new Uint8Array(X + 1); const P = [];
for (let i = 2; i <= X; i++) { if (!sieve[i]) { P.push(i); if (i * i <= X) for (let j = i * i; j <= X; j += i) sieve[j] = 1; } }
const n = P.length; const pr = Uint32Array.from(P); P.length = 0;
let best = new Float64Array(n).fill(0); // length 1: last gap 0 (treated as "any gap allowed")
const reach = new Float64Array(n); const nxt = new Float64Array(n);
const tab = {}; for (const l of fs.readFileSync(process.argv[3], 'utf8').split('\n')) { const t = l.trim().split(/\s+/); if (t.length >= 2) tab[+t[0]] = +t[1]; }
let k = 1, first = 0, ok = 0, bad = 0; if (tab[1] === 2) ok++; else bad++;
while (true) {
  // earliest reachable value from each i: pr[i] + max(best[i],1); these are nondecreasing? not necessarily -> bucket by target index
  // target index of the first prime >= pr[i]+g: monotone search via binary search
  const tgt = new Int32Array(n - first);
  for (let i = first; i < n; i++) { const g = best[i]; if (g === Infinity) { tgt[i - first] = -1; continue; } const t = pr[i] + Math.max(g, 1); if (t > X) { tgt[i - first] = -1; continue; }
    let lo = i + 1, hi = n; while (lo < hi) { const mid = (lo + hi) >>> 1; if (pr[mid] < t) lo = mid + 1; else hi = mid; } tgt[i - first] = lo < n ? lo : -1; }
  const arrive = new Float64Array(n); // max pr[i] whose first reachable index is m
  for (let i = first; i < n; i++) { const m = tgt[i - first]; if (m >= 0 && pr[i] > arrive[m]) arrive[m] = pr[i]; }
  let mx = 0, nf = -1;
  for (let m = first; m < n; m++) { if (arrive[m] > mx) mx = arrive[m]; if (mx > 0) { nxt[m] = pr[m] - mx; if (nf < 0) nf = m; } else nxt[m] = Infinity; }
  if (nf < 0) break;
  for (let m = first; m < n; m++) best[m] = nxt[m];
  first = nf; k++;
  if (tab[k] === pr[first]) ok++; else { bad++; if (bad < 5) console.log('DIFF k', k, pr[first], tab[k]); }
}
console.log(`X=${X}: computed Q(k) for k<=${k}; agree with table ${ok}, differ ${bad}; table has ${Object.keys(tab).length} rows`);
