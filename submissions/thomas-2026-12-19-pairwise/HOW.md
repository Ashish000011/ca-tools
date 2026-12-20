Construction: Direct products of strength-two arrays with deletion of rows made constant at disjoint symbol sets, and missing-pair-guided simulated annealing for two small arrays.
Built from: The source arrays listed below, in their stored row and column order.
Program: Follow the product recipe or use the JavaScript repair function with the parameters below.
AI tools used: yes

## Sources

The input files are in `table/arrays/` at [the table snapshot](https://github.com/chrispbsmolen/ca-tools/tree/46a15538b4dae1c3c03fc90b3afab80fa4066d8a/table/arrays). The table is C. Smolen, *ca-tools: a maintained table of covering arrays*, [doi:10.5281/zenodo.24168008](https://doi.org/10.5281/zenodo.24168008).

- `CA_104_2_33_8.txt` by Yang Yu, extending Giovanni Arangio’s array.
- `CA_105_2_13_9.txt` by Colbourn, Martirosyan, Mullen, Shasha, Sherwood and Yucas.
- `CA_117_2_28_9.txt` by Yang Yu, extending Giovanni Arangio’s array.
- `CA_16_2_5_4.txt` by R. C. Bose’s orthogonal array, via C. J. Colbourn and Aaron Dwyer’s CA_Database.
- `CA_36_2_89_4.txt` by Bai XunDi, building on Christopher Smolen’s starting array.
- `CA_49_2_8_7.txt` by R. C. Bose’s orthogonal array, via C. J. Colbourn and Aaron Dwyer’s CA_Database.
- `CA_64_2_23_6.txt` by Ryan Thomas, building on Lkhagvajargal Batzorig’s array.
- `CA_64_2_9_8.txt` by R. C. Bose’s orthogonal array, via C. J. Colbourn and Aaron Dwyer’s CA_Database.
- `CA_70_2_12_7.txt` by Lkhagvajargal Batzorig.
- `CA_78_2_11_8.txt` by Karen Meagher and Brett Stevens.
- `CA_81_2_10_9.txt` by R. C. Bose’s orthogonal array, via C. J. Colbourn and Aaron Dwyer’s CA_Database.
- `CA_81_2_18_7.txt` by Lkhagvajargal Batzorig.
- `CA_88_2_17_8.txt` by Yang Yu, extending Giovanni Arangio’s array.
- `CA_98_2_11_9.txt` by Matt Van Horn, extending the order-nine orthogonal array.

## Direct products

The construction follows Colbourn, Martirosyan, Mullen, Shasha, Sherwood and Yucas, *Products of mixed covering arrays of strength two*, doi:10.1002/jcd.20065. The table already gives derived bounds for all eight product parameter sets. Five files realize those bounds explicitly. Three reduce them by deleting more constant rows.

Take the input arrays A and B, over alphabet `0..v-1`. The row indices below are zero-based. In A, assign the listed rows the constant symbols `0, 1, ...` in their listed order. In B, start the constant symbols at the number of listed rows for A. Make those assignments by relabeling each column independently. For every column, assign remaining original symbols in increasing order to the remaining labels in increasing order. Delete the listed rows.

Index output columns by `(i, j)`, in lexicographic order, where `i` indexes A and `j` indexes B. For each remaining A row in input order, output the symbol in column `i` at every `(i, j)`. Then for each remaining B row in input order, output the symbol in column `j` at every `(i, j)`.

For two distinct output columns, at least one of their component indices differs. Any ordered pair of distinct symbols can therefore be covered by the corresponding input array. Deleted rows are constant, so they cannot remove any such pair. For a diagonal pair `(x, x)`, use the input from which the constant `x` was retained. A two-column projection of that input covers `(x, x)` before the deletion. If the two component indices coincide, a single-column occurrence of `x` suffices. In either case, deleting constants of other symbols preserves that occurrence.

| Output | A | Rows removed from A | B | Rows removed from B |
| --- | --- | --- | --- | --- |
| `CA_50_2_445_4.txt` | `CA_16_2_5_4.txt` | 0 | `CA_36_2_89_4.txt` | 0 |
| `CA_126_2_144_7.txt` | `CA_49_2_8_7.txt` | 0 | `CA_81_2_18_7.txt` | 63, 70, 75 |
| `CA_150_2_153_8.txt` | `CA_64_2_9_8.txt` | 0 | `CA_88_2_17_8.txt` | 0 |
| `CA_164_2_187_8.txt` | `CA_78_2_11_8.txt` | 0 | `CA_88_2_17_8.txt` | 0 |
| `CA_165_2_297_8.txt` | `CA_64_2_9_8.txt` | 0 | `CA_104_2_33_8.txt` | 24, 52 |
| `CA_196_2_280_9.txt` | `CA_81_2_10_9.txt` | 0 | `CA_117_2_28_9.txt` | 0 |
| `CA_211_2_308_9.txt` | `CA_98_2_11_9.txt` | 0, 5, 82 | `CA_117_2_28_9.txt` | 0 |
| `CA_220_2_364_9.txt` | `CA_105_2_13_9.txt` | 0 | `CA_117_2_28_9.txt` | 0 |

## Annealed arrays

For 63 rows and 23 columns, remove one row from `CA_64_2_23_6.txt`, then repair uncovered interactions. For 71 rows and 13 columns, append one row and one column to `CA_70_2_12_7.txt`, then repair uncovered interactions. The latter supplies an explicit array at the existing 71-row cited bound.

Parse each input as whitespace-separated integers. In JavaScript on V8, call `repair(base, 63, 23, 2, 42000, 2, 6, false)` and `repair(base, 71, 13, 1, 18000, 1, 7, true)` respectively. Write `result.rows` one space-separated row per line, with a final newline.

```js
function repair(base,N,K,seed,steps,mode=0,V=6,cold=false){
let state=seed|0;function random(){state^=state<<13;state^=state>>>17;state^=state<<5;return (state>>>0)/4294967296;}
const W=base[0].length, B=base.length, V2=V*V;
let order=Array.from({length:W},(_,i)=>i);
if(W>K){for(let i=order.length-1;i>0;i--){const j=(random()*(i+1))|0;[order[i],order[j]]=[order[j],order[i]];}}
let rows=base.map(row=>order.slice(0,K).map(i=>row[i]));
while(rows.length>N){
 const counts=new Uint32Array(K*K*V2);for(const a of rows)for(let i=0;i<Math.min(W,K);i++)for(let j=i+1;j<Math.min(W,K);j++)counts[(i*K+j)*V2+V*a[i]+a[j]]++;
 const score=rows.map(a=>{let n=0;for(let i=0;i<Math.min(W,K);i++)for(let j=i+1;j<Math.min(W,K);j++)n+=counts[(i*K+j)*V2+V*a[i]+a[j]]===1;return n+random()*(mode?9:3);});
 rows.splice(score.indexOf(Math.min(...score)),1);
}
while(rows.length<N)rows.push(Array.from({length:Math.min(W,K)},()=>random()*V|0));
for(let c=W;c<K;c++){
 for(let i=0;i<N;i++)rows[i].push(i%V);
 for(let i=N-1;i>0;i--){const j=random()*(i+1)|0;[rows[i][c],rows[j][c]]=[rows[j][c],rows[i][c]];}
}
const R=Uint8Array.from(rows.flat()),P=K*(K-1)/2,L=P*V2;
const A=new Int16Array(L),Bcol=new Int16Array(L),U=new Uint8Array(L),Z=new Uint8Array(L),ix=new Int32Array(K*K),weights=new Int8Array(K*K), rev=new Int8Array(K*K);
let pair=0;
for(let i=0;i<K;i++)for(let j=i+1;j<K;j++){
 let off=pair++*V2;
 ix[i*K+j]=ix[j*K+i]=off;weights[i*K+j]=V;rev[i*K+j]=1;weights[j*K+i]=1;rev[j*K+i]=V;
 for(let a=0;a<V;a++)for(let b=0;b<V;b++){let m=off+V*a+b;A[m]=i;Bcol[m]=j;U[m]=a;Z[m]=b;}
}
const counts=new Int16Array(L),miss=new Int32Array(L),pos=new Int32Array(L); pos.fill(-1);
for(let r=0;r<N;r++)for(let i=0;i<K;i++)for(let j=i+1;j<K;j++)counts[ix[i*K+j]+V*R[r*K+i]+R[r*K+j]]++;
let M=0;for(let i=0;i<L;i++)if(!counts[i]){pos[i]=M;miss[M++]=i;}
let best=M,bestRows=R.slice();
for(let q=0;q<steps&&M;q++){
 const m=miss[random()*M|0],i=A[m],j=Bcol[m],a=U[m],b=Z[m];
 let bestScore=Infinity,br=-1,bc=-1,bv=-1,bd=0;
 const heat=cold?((mode===2?0.20:0.10)+(mode===2?0.35:0.33)*(1-(q%3500)/3500)):((mode===2?0.57:0.35)+(mode===2?0.62:0.53)*(1-(q%9000)/9000));
 for(let r=0;r<N;r++){
  const off=r*K, ri=R[off+i],rj=R[off+j];if(ri!==a&&rj!==b)continue;
  const c=ri===a?j:i,val=ri===a?b:a,old=R[off+c],d=val-old,co=c*K;
  let diff=0;
  for(let h=0;h<K;h++)if(h!==c){const o=co+h, w=weights[o],p=ix[o]+w*old+rev[o]*R[off+h];diff+=(counts[p]===1)-(counts[p+d*w]===0);}
  const score=diff-heat*Math.log(-Math.log(Math.max(random(),1e-9)));
  if(score<bestScore){bestScore=score;br=r;bc=c;bv=val;bd=diff;}
 }
 if(br<0)break;
 if(bd>0&&random()>=Math.exp(-bd/heat))continue;
 const off=br*K,co=bc*K,old=R[off+bc],d=bv-old;
 for(let h=0;h<K;h++)if(h!==bc){const o=co+h,w=weights[o],p=ix[o]+w*old+rev[o]*R[off+h],p2=p+d*w;
  if(--counts[p]===0){pos[p]=M;miss[M++]=p;}
  if(counts[p2]++===0){const at=pos[p2],last=miss[--M];miss[at]=last;pos[last]=at;pos[p2]=-1;}
 }
 R[off+bc]=bv;
 if(M<best){best=M;bestRows=R.slice();}
}
return {t:2,v:V,k:K,N,seed,steps,mode,best,rows:Array.from({length:N},(_,r)=>Array.from(bestRows.subarray(r*K,(r+1)*K)))};
}
```
