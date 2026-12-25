// From a 225-row AGL(1,5) partial with a few uncovered orbits, find ONE extra starter row that covers all of them.
// partial + its 20 images = a full CA(245;3,13,5) in which 20 rows are nearly pure filler.
import fs from "fs";
const v = 5, k = 13;
const T = []; for (let a = 0; a < k; a++) for (let b = a + 1; b < k; b++) for (let c = b + 1; c < k; c++) T.push([a, b, c]);
const G = []; for (let m = 1; m < v; m++) for (let b = 0; b < v; b++) G.push(x => (m * x + b) % v);
for (let i = 1; i <= 5; i++) {
  const rows = fs.readFileSync(`out/sa8_B225_${i}/partial_N225.txt`, "utf8").split(/\r?\n/).filter(l => l && l[0] !== "#").map(l => l.trim().split(/\s+/).map(Number));
  const unc = [];
  T.forEach((t, ti) => { const seen = new Set(rows.map(r => r[t[0]] * 25 + r[t[1]] * 5 + r[t[2]])); const miss = []; for (let x = 0; x < 125; x++) if (!seen.has(x)) miss.push([Math.floor(x / 25), Math.floor(x / 5) % 5, x % 5]); if (miss.length) unc.push({ t, miss }); });
  const total = unc.reduce((s, u) => s + u.miss.length, 0);
  // split each column set's missing tuples into orbits, then backtrack over one representative per orbit
  const targets = [];
  for (const u of unc) { const left = new Map(u.miss.map(m => [m.join(), m])); while (left.size) { const m = [...left.values()][0]; const orb = G.map(g => m.map(g)); orb.forEach(o => left.delete(o.join())); targets.push({ t: u.t, orb }); } }
  let sol = null; const s = Array(k).fill(-1);
  const rec = j => { if (j === targets.length) { sol = s.slice(); return true; } const { t, orb } = targets[j]; for (const o of orb) { if (t.every((c, q) => s[c] < 0 || s[c] === o[q])) { const old = t.map(c => s[c]); t.forEach((c, q) => s[c] = o[q]); if (rec(j + 1)) return true; t.forEach((c, q) => s[c] = old[q]); } } return false; };
  const ok = rec(0);
  const cols = new Set(targets.flatMap(x => x.t));
  console.log(`seed ${i}: rows ${rows.length}, uncovered tuples ${total} in ${targets.length} orbits on column sets ${targets.map(x => x.t.join("-")).join(" ")}; one starter covers all: ${ok}; columns untouched: ${k - cols.size}`);
  if (ok) { const st = sol.map(x => x < 0 ? Math.floor(Math.random() * v) : x); const all = rows.concat(G.map(g => st.map(g))); fs.writeFileSync(`out/seed245_${i}.txt`, all.map(r => r.join(" ")).join("\n") + "\n"); }
}
