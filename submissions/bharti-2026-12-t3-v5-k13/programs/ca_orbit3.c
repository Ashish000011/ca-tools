// Orbit-level tabu search for group-developed covering arrays (Gemini's "never expand" design).
// Array = v constant rows + {g(s) : g in G, s in starters}. G acts freely on non-constant t-tuples,
// so starter s covers, on column set T, exactly the G-orbit of s|T. We track cov[T][orbit] only.
// Build: gcc -O3 -march=native -o ca_orbit3 ca_orbit3.c -lm
// Usage: ca_orbit3 t k v group m seconds seed outdir mode [starter_file]
//   mode: tabu  = original tabu (64-bit tabu stamps)
//         wtabu = tabu on a weighted objective (breakout / clause weighting): at each local minimum the
//                 weights of all uncovered targets go up by 1; occasionally all weights are smoothed down
//         sa    = simulated annealing on the focused neighbourhood with reheats
//   All modes: on stagnation, restart from the best configuration seen (plus a small kick) half the time.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <time.h>
#include <math.h>

static int T, K, V, G, M, N;
static int perm[512][32], inv[512][32];
static int ncomb, ntup, norb;
static int *combCols, *orbOf, *pw, **orbMembers; // orbOf[tuple] = orbit id, -1 for constant tuples
static int *cov, *uncPos, *uncList, nunc, *wt;
static long total;
static int **colCombs, *colNComb, **colPos;
static int **S; static long long **tabu;

static uint64_t rs;
static inline uint64_t rnd(void){ rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return rs; }
static inline int rndi(int n){ return (int)(rnd() % (uint64_t)n); }
static void uncAdd(int id){ uncPos[id] = nunc; uncList[nunc++] = id; }
static void uncDel(int id){ int p = uncPos[id], last = uncList[--nunc]; uncList[p] = last; uncPos[last] = p; uncPos[id] = -1; }

static int gf4mul(int a, int b){ static const int L[4] = {-1,0,1,2}, E[3] = {1,2,3}; if (!a || !b) return 0; return E[(L[a]+L[b]) % 3]; }
static int fadd(int a, int b){ return V == 4 ? (a ^ b) : (a + b) % V; }
static int fmul(int a, int b){ return V == 4 ? gf4mul(a, b) : (a * b) % V; }
static void buildGroup(const char *name){
  G = 0;
  if (!strcmp(name, "agl")) for (int a = 1; a < V; a++) for (int b = 0; b < V; b++){ for (int x = 0; x < V; x++) perm[G][x] = fadd(fmul(a, x), b); G++; }
  else if (!strcmp(name, "dih")) for (int sg = 0; sg < 2; sg++) for (int b = 0; b < V; b++){ for (int x = 0; x < V; x++) perm[G][x] = ((sg ? (V-x)%V : x) + b) % V; G++; }
  else if (!strcmp(name, "cyc")) for (int b = 0; b < V; b++){ for (int x = 0; x < V; x++) perm[G][x] = (x + b) % V; G++; }
  else if (!strcmp(name, "triv")){ for (int x = 0; x < V; x++) perm[0][x] = x; G = 1; }  // no symmetry: plain row-level search
  else { fprintf(stderr, "unknown group\n"); exit(2); }
  for (int g = 0; g < G; g++){ int seen = 0; for (int x = 0; x < V; x++){ inv[g][perm[g][x]] = x; seen |= 1 << perm[g][x]; } if (seen != (1<<V)-1){ fprintf(stderr, "not a permutation group for this v\n"); exit(2); } }
}

static inline int tupS(int s, int cb){ int x = 0; const int *cc = combCols + cb*T; for (int i = 0; i < T; i++) x += S[s][cc[i]] * pw[i]; return x; }
static inline void covInc(int cb, int tp){ int o = orbOf[tp]; if (o < 0) return; int id = cb*norb + o; if (cov[id]++ == 0) uncDel(id); }
static inline void covDec(int cb, int tp){ int o = orbOf[tp]; if (o < 0) return; int id = cb*norb + o; if (--cov[id] == 0) uncAdd(id); }

// returns unweighted change in #uncovered; *wd = weighted change
static int delta(int s, int c, int nv, int *wd){
  int ov = S[s][c], d = 0, w = 0;
  for (int j = 0; j < colNComb[c]; j++){
    int cb = colCombs[c][j], t0 = tupS(s, cb), t1 = t0 + (nv - ov) * pw[colPos[c][j]];
    int o0 = orbOf[t0], o1 = orbOf[t1];
    if (o0 == o1) continue;
    if (o0 >= 0 && cov[cb*norb + o0] == 1){ d++; w += wt[cb*norb + o0]; }
    if (o1 >= 0 && cov[cb*norb + o1] == 0){ d--; w -= wt[cb*norb + o1]; }
  }
  *wd = w; return d;
}
static void rebuild(void){
  memset(cov, 0, sizeof(int)*total); nunc = 0; for (long i = 0; i < total; i++) uncAdd((int)i);
  for (int s = 0; s < M; s++) for (int cb = 0; cb < ncomb; cb++) covInc(cb, tupS(s, cb));
}
static void move(int s, int c, int nv){
  int ov = S[s][c];
  for (int j = 0; j < colNComb[c]; j++){
    int cb = colCombs[c][j], t0 = tupS(s, cb), t1 = t0 + (nv - ov) * pw[colPos[c][j]];
    covInc(cb, t1); covDec(cb, t0);
  }
  S[s][c] = nv;
}
static void addStarter(int s, int sign){ for (int cb = 0; cb < ncomb; cb++){ int tp = tupS(s, cb); if (sign > 0) covInc(cb, tp); else covDec(cb, tp); } }

static void save(const char *dir){
  char fn[512]; snprintf(fn, sizeof fn, "%s/CA_%d_%d_%d_%d.txt", dir, N, T, K, V);
  FILE *f = fopen(fn, "w"); if (!f){ perror(fn); return; }
  fprintf(f, "# CA(%d;%d,%d,%d): %d constant rows + %d starter rows developed by a group of order %d\n", N, T, K, V, V, M, G);
  for (int x = 0; x < V; x++){ for (int c = 0; c < K; c++) fprintf(f, c ? " %d" : "%d", x); fputc('\n', f); }
  for (int s = 0; s < M; s++) for (int g = 0; g < G; g++){ for (int c = 0; c < K; c++) fprintf(f, c ? " %d" : "%d", perm[g][S[s][c]]); fputc('\n', f); }
  fclose(f);
  snprintf(fn, sizeof fn, "%s/starters_%d_%d_%d_%d.txt", dir, N, T, K, V);
  f = fopen(fn, "w"); if (f){ for (int s = 0; s < M; s++){ for (int c = 0; c < K; c++) fprintf(f, c ? " %d" : "%d", S[s][c]); fputc('\n', f); } fclose(f); }
  printf("FOUND N=%d (m=%d)\n", N, M); fflush(stdout);
}
// best partial (fewest uncovered (T,orbit) pairs) at the current m, written as an expanded array
static int **bestS; static int bestSaved = 1 << 30;
static void snapBest(void){ for (int s = 0; s < M; s++) memcpy(bestS[s], S[s], sizeof(int)*K); }
static void writeBest(const char *dir, int u){
  if (u >= bestSaved) return; bestSaved = u;
  char fn[512]; snprintf(fn, sizeof fn, "%s/partial_N%d.txt", dir, N);
  FILE *f = fopen(fn, "w"); if (!f) return;
  fprintf(f, "# partial CA(%d;%d,%d,%d): %d uncovered (column-set, orbit) pairs; %d constant rows + %d starters x |G|=%d\n", N, T, K, V, u, V, M, G);
  for (int x = 0; x < V; x++){ for (int c = 0; c < K; c++) fprintf(f, c ? " %d" : "%d", x); fputc('\n', f); }
  for (int s = 0; s < M; s++) for (int g = 0; g < G; g++){ for (int c = 0; c < K; c++) fprintf(f, c ? " %d" : "%d", perm[g][bestS[s][c]]); fputc('\n', f); }
  fclose(f);
  printf("PARTIAL N=%d uncovered_orbits=%d\n", N, u); fflush(stdout);
}
static void dropStarter(void){
  int best = -1, bu = 1 << 30;
  for (int s = 0; s < M; s++){ addStarter(s, -1); if (nunc < bu || (nunc == bu && rndi(2))){ bu = nunc; best = s; } addStarter(s, +1); }
  addStarter(best, -1);
  int *tmp = S[best]; S[best] = S[M-1]; S[M-1] = tmp; long long *tt = tabu[best]; tabu[best] = tabu[M-1]; tabu[M-1] = tt;
  M--; N -= G;
}

int main(int argc, char **argv){
  if (argc < 10){ fprintf(stderr, "usage: %s t k v group m seconds seed outdir mode(tabu|wtabu|sa) [starters]\n", argv[0]); return 2; }
  const char *mode = argv[9]; int MODE = !strcmp(mode, "tabu") ? 0 : !strcmp(mode, "wtabu") ? 1 : !strcmp(mode, "sa") ? 2 : -1;
  if (MODE < 0){ fprintf(stderr, "unknown mode\n"); return 2; }
  T = atoi(argv[1]); K = atoi(argv[2]); V = atoi(argv[3]); buildGroup(argv[4]); M = atoi(argv[5]);
  double secs = atof(argv[6]); rs = strtoull(argv[7], 0, 10) * 2654435761ULL + 88172645463325252ULL; const char *dir = argv[8];
  N = V + M*G;
  pw = malloc(sizeof(int)*(T+1)); pw[0] = 1; for (int i = 1; i <= T; i++) pw[i] = pw[i-1]*V; ntup = pw[T];
  // orbits of t-tuples under G
  orbOf = malloc(sizeof(int)*ntup); for (int i = 0; i < ntup; i++) orbOf[i] = -2;
  orbMembers = malloc(sizeof(int*)*ntup); norb = 0;
  for (int x = 0; x < ntup; x++){
    if (orbOf[x] != -2) continue;
    int dig[16], y = x, isConst = 1; for (int i = 0; i < T; i++){ dig[i] = y % V; y /= V; if (dig[i] != dig[0]) isConst = 0; }
    if (isConst){ orbOf[x] = -1; continue; }
    orbMembers[norb] = malloc(sizeof(int)*G);
    for (int g = 0; g < G; g++){ int z = 0; for (int i = 0; i < T; i++) z += perm[g][dig[i]] * pw[i]; if (orbOf[z] != -2 && orbOf[z] != norb){ fprintf(stderr, "orbit clash\n"); exit(3); } orbOf[z] = norb; orbMembers[norb][g] = z; }
    norb++;
  }
  // check freeness: every orbit has exactly G distinct members
  for (int o = 0; o < norb; o++) for (int a = 0; a < G; a++) for (int b = a+1; b < G; b++) if (orbMembers[o][a] == orbMembers[o][b]){ fprintf(stderr, "group does not act freely: orbit %d\n", o); exit(3); }
  { long long c = 1; for (int i = 0; i < T; i++) c = c*(K-i)/(i+1); ncomb = (int)c; }
  combCols = malloc(sizeof(int)*ncomb*T);
  { int cc[16]; for (int i = 0; i < T; i++) cc[i] = i; int n = 0;
    while (1){ memcpy(combCols + n*T, cc, sizeof(int)*T); n++; int i = T-1; while (i >= 0 && cc[i] == K-T+i) i--; if (i < 0) break; cc[i]++; for (int j = i+1; j < T; j++) cc[j] = cc[j-1]+1; } }
  colNComb = calloc(K, sizeof(int)); colCombs = malloc(sizeof(int*)*K); colPos = malloc(sizeof(int*)*K);
  for (int cb = 0; cb < ncomb; cb++) for (int i = 0; i < T; i++) colNComb[combCols[cb*T+i]]++;
  for (int c = 0; c < K; c++){ colCombs[c] = malloc(sizeof(int)*colNComb[c]); colPos[c] = malloc(sizeof(int)*colNComb[c]); colNComb[c] = 0; }
  for (int cb = 0; cb < ncomb; cb++) for (int i = 0; i < T; i++){ int c = combCols[cb*T+i]; colCombs[c][colNComb[c]] = cb; colPos[c][colNComb[c]++] = i; }
  total = (long)ncomb*norb;
  wt = malloc(sizeof(int)*total); for (long i = 0; i < total; i++) wt[i] = 1;
  cov = calloc(total, sizeof(int)); uncPos = malloc(sizeof(int)*total); uncList = malloc(sizeof(int)*total); nunc = 0;
  for (long i = 0; i < total; i++) uncAdd((int)i);
  S = malloc(sizeof(int*)*M); tabu = malloc(sizeof(int*)*M);
  int loaded = 0;
  bestS = malloc(sizeof(int*)*M);
  for (int s = 0; s < M; s++){ S[s] = calloc(K, sizeof(int)); tabu[s] = calloc(K, sizeof(long long)); bestS[s] = calloc(K, sizeof(int)); }
  if (argc > 10){ FILE *f = fopen(argv[10], "r"); char line[65536];
    while (f && loaded < M && fgets(line, sizeof line, f)){ if (line[0]=='#'||line[0]=='\n'||line[0]=='\r') continue; char *p = line; for (int c = 0; c < K; c++) S[loaded][c] = (int)strtol(p, &p, 10); loaded++; }
    if (f) fclose(f); }
  for (int s = loaded; s < M; s++) for (int c = 0; c < K; c++) S[s][c] = rndi(V);
  for (int s = 0; s < M; s++) addStarter(s, +1);
  printf("t=%d k=%d v=%d |G|=%d orbits=%d m=%d N=%d targets=%ld uncovered=%d loaded=%d\n", T, K, V, G, norb, M, N, total, nunc, loaded); fflush(stdout);

  clock_t start = clock(); long long it = 0; int best = nunc; long long lastImp = 0; snapBest();
  int tenure = 2 + (M*K)/16; if (tenure > 60) tenure = 60;
  double temp = 2.0, tmin = 0.08, treheat = 1.0, cool = 0.9999993; int smoothPct = 2; long long stagLimit = 2000000, restarts = 0;
  { const char *e; if ((e = getenv("CA_STAG"))) stagLimit = atoll(e); if ((e = getenv("CA_TMIN"))) tmin = atof(e);
    if ((e = getenv("CA_COOL"))) cool = atof(e); if ((e = getenv("CA_SMOOTH"))) smoothPct = atoi(e);
    if ((e = getenv("CA_T0"))) temp = atof(e); if ((e = getenv("CA_TREHEAT"))) treheat = atof(e); }
  int kick = getenv("CA_KICK") ? atoi(getenv("CA_KICK")) : 1 + M/4;
  int cap = M*G*T + 8; int *cs = malloc(sizeof(int)*cap), *cc = malloc(sizeof(int)*cap), *cv = malloc(sizeof(int)*cap);
  while (1){
    if (nunc == 0){ save(dir); if (M <= 1) break; dropStarter(); best = nunc; snapBest(); bestSaved = 1 << 30; lastImp = it; continue; }
    if ((it & 1023) == 0){
      double el = (double)(clock() - start)/CLOCKS_PER_SEC; if (el > secs) break;
      if ((it & ((1<<20)-1)) == 0){ printf("[%.0fs] N=%d uncovered=%d best=%d it=%lld\n", el, N, nunc, best, it); fflush(stdout); }
      if ((it & ((1<<22)-1)) == 0) writeBest(dir, best);
    }
    it++;
    int id = uncList[rndi(nunc)], cb = id / norb, o = id % norb;
    const int *cols = combCols + cb*T;
    int nc = 0;
    for (int s = 0; s < M; s++){
      int cur[16]; for (int i = 0; i < T; i++) cur[i] = S[s][cols[i]];
      for (int g = 0; g < G; g++){
        int z = orbMembers[o][g], mis = 0, mc = -1, mv = 0;
        for (int i = 0; i < T; i++){ int w = (z / pw[i]) % V; if (cur[i] != w){ if (++mis > 1) break; mc = cols[i]; mv = w; } }
        if (mis == 1){ cs[nc] = s; cc[nc] = mc; cv[nc] = mv; nc++; }
      }
    }
    if (nc == 0){ int s = rndi(M), c = rndi(K), nv = rndi(V); if (nv == S[s][c]) nv = (nv+1) % V; move(s, c, nv); continue; }
    if (MODE == 2){ // simulated annealing on the focused neighbourhood
      int j = rndi(nc), wd, d = delta(cs[j], cc[j], cv[j], &wd);
      if (d <= 0 || (double)(rnd() >> 11) * (1.0/9007199254740992.0) < exp(-d / temp)) move(cs[j], cc[j], cv[j]);
      temp *= cool; if (temp < tmin) temp = tmin;
    } else {
      int bd = 1 << 30, bi = -1, ties = 0;
      for (int j = 0; j < nc; j++){
        int wd, d = delta(cs[j], cc[j], cv[j], &wd), key = MODE == 1 ? wd : d;
        if (tabu[cs[j]][cc[j]] > it && !(nunc + d < best)) continue;
        if (key < bd){ bd = key; bi = j; ties = 1; } else if (key == bd && rndi(++ties) == 0) bi = j;
      }
      if (MODE == 1 && bd >= 0){ // local minimum of the weighted objective: breakout
        if (rndi(100) < smoothPct){ for (long i = 0; i < total; i++) if (wt[i] > 1) wt[i]--; }
        else for (int q = 0; q < nunc; q++) wt[uncList[q]]++;
      }
      if (bi < 0){ int s = rndi(M), c = rndi(K), nv = rndi(V); if (nv == S[s][c]) nv = (nv+1) % V; move(s, c, nv); continue; }
      move(cs[bi], cc[bi], cv[bi]);
      tabu[cs[bi]][cc[bi]] = it + tenure + rndi(tenure);
    }
    if (nunc < best){ best = nunc; lastImp = it; snapBest(); }
    else if (it - lastImp > stagLimit){ // stagnation: half the time go back to the best configuration, then kick
      if (rndi(2)){ for (int s = 0; s < M; s++) memcpy(S[s], bestS[s], sizeof(int)*K); rebuild(); }
      for (int q = 0; q < kick; q++){ int s = rndi(M), c = rndi(K), nv = rndi(V); if (nv != S[s][c]) move(s, c, nv); }
      if (MODE == 2) temp = treheat;
      lastImp = it; restarts++;
    }
  }
  if (nunc > 0) writeBest(dir, best);
  printf("END N=%d uncovered=%d best=%d it=%lld restarts=%lld mode=%s\n", N, nunc, best, it, restarts, mode);
  return 0;
}

