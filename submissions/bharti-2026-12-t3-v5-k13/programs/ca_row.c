// Row-level simulated annealing for covering arrays, no symmetry assumed.
// Two kinds of move: (a) focused: make one uncovered tuple covered by changing 1 (sometimes 2) cells of a row;
// (b) drift: change a random cell. Drift moves with zero cost let "don't care" cells wander, which frees other rows.
// Each time everything is covered: save the array, delete the row that is the only cover of the fewest tuples, go on.
// Build: gcc -O3 -march=native -o ca_row ca_row.c -lm
// Usage: ca_row t k v init_file seconds seed outdir temperature [pfocus]
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <math.h>
#include <time.h>
static int T,K,V,N,ncomb,ntup; static uint8_t *A,*B; static int *cc,*pw; static uint16_t *cov; static int *pos,*lst,nunc;
static int nj; static int *J_cb,*J_cw,*J_oc,*J_ow; // per column c, nj entries
static uint64_t rs; static inline uint64_t rnd(void){ rs^=rs<<13; rs^=rs>>7; rs^=rs<<17; return rs*2685821657736338717ULL; }
static inline uint32_t rndi(uint32_t n){ return (uint32_t)(((rnd()>>32)*(uint64_t)n)>>32); }
static inline double rndu(void){ return (double)(rnd()>>11)*(1.0/9007199254740992.0); }
static inline void add(int id){ pos[id]=nunc; lst[nunc++]=id; }
static inline void del(int id){ int p=pos[id],l=lst[--nunc]; lst[p]=l; pos[l]=p; pos[id]=-1; }
static inline int delta(int r,int c,int nv){
  const uint8_t *R=A+(size_t)r*K; int ov=R[c],d=0; const int *cb=J_cb+c*nj,*cw=J_cw+c*nj,*oc=J_oc+(size_t)c*nj*(T-1),*ow=J_ow+(size_t)c*nj*(T-1);
  for(int j=0;j<nj;j++){ int b=0; for(int i=0;i<T-1;i++) b+=R[oc[j*(T-1)+i]]*ow[j*(T-1)+i];
    const uint16_t *q=cov+(size_t)cb[j]*ntup+b; d+=(q[ov*cw[j]]==1); d-=(q[nv*cw[j]]==0); }
  return d; }
static void apply(int r,int c,int nv){
  uint8_t *R=A+(size_t)r*K; int ov=R[c]; const int *cb=J_cb+c*nj,*cw=J_cw+c*nj,*oc=J_oc+(size_t)c*nj*(T-1),*ow=J_ow+(size_t)c*nj*(T-1);
  for(int j=0;j<nj;j++){ int b=0; for(int i=0;i<T-1;i++) b+=R[oc[j*(T-1)+i]]*ow[j*(T-1)+i]; int base=cb[j]*ntup+b;
    int a=base+ov*cw[j],z=base+nv*cw[j]; if(cov[z]++==0) del(z); if(--cov[a]==0) add(a); }
  R[c]=(uint8_t)nv; }
static inline int tup(const uint8_t*R,int cb){ int x=0; for(int i=0;i<T;i++) x+=R[cc[cb*T+i]]*pw[i]; return x; }
static void rebuild(void){ memset(cov,0,sizeof(uint16_t)*(size_t)ncomb*ntup); nunc=0;
  for(int r=0;r<N;r++) for(int cb=0;cb<ncomb;cb++) cov[(size_t)cb*ntup+tup(A+(size_t)r*K,cb)]++;
  for(int id=0;id<ncomb*ntup;id++){ pos[id]=-1; if(!cov[id]) add(id); } }
static int uniq(int r){ int u=0; for(int cb=0;cb<ncomb;cb++) u+=(cov[(size_t)cb*ntup+tup(A+(size_t)r*K,cb)]==1); return u; }
static void save(const char*dir){ char fn[512]; snprintf(fn,sizeof fn,"%s/CA_%d_%d_%d_%d.txt",dir,N,T,K,V); FILE*f=fopen(fn,"w"); if(!f){perror(fn);return;}
  for(int r=0;r<N;r++){ for(int c=0;c<K;c++) fprintf(f,c?" %d":"%d",A[(size_t)r*K+c]); fputc('\n',f);} fclose(f); printf("FOUND N=%d\n",N); fflush(stdout); }
static void dropRow(void){ int b=1<<30,br=0,t=0; for(int r=0;r<N;r++){ int u=uniq(r); if(u<b){b=u;br=r;t=1;} else if(u==b&&rndi(++t)==0) br=r; }
  memmove(A+(size_t)br*K,A+(size_t)(N-1)*K,K); N--; rebuild(); printf("  now N=%d, %d uncovered after deleting the cheapest row\n",N,nunc); fflush(stdout); }
int main(int argc,char**argv){
  if(argc<9){ fprintf(stderr,"usage: %s t k v init seconds seed outdir temperature [pfocus]\n",argv[0]); return 2; }
  T=atoi(argv[1]);K=atoi(argv[2]);V=atoi(argv[3]); double secs=atof(argv[5]); rs=strtoull(argv[6],0,10)*0x9E3779B97F4A7C15ULL+1; const char*dir=argv[7]; double temp=atof(argv[8]); double pf=argc>9?atof(argv[9]):0.3;
  pw=malloc(sizeof(int)*(T+1)); pw[0]=1; for(int i=1;i<=T;i++) pw[i]=pw[i-1]*V; ntup=pw[T];
  { long long c=1; for(int i=0;i<T;i++) c=c*(K-i)/(i+1); ncomb=(int)c; }
  cc=malloc(sizeof(int)*ncomb*T); { int x[16],n=0; for(int i=0;i<T;i++) x[i]=i; for(;;){ memcpy(cc+n*T,x,sizeof(int)*T); n++; int i=T-1; while(i>=0&&x[i]==K-T+i) i--; if(i<0) break; x[i]++; for(int j=i+1;j<T;j++) x[j]=x[j-1]+1; } }
  nj=(int)((long long)ncomb*T/K); J_cb=malloc(sizeof(int)*K*nj); J_cw=malloc(sizeof(int)*K*nj); J_oc=malloc(sizeof(int)*(size_t)K*nj*(T-1)); J_ow=malloc(sizeof(int)*(size_t)K*nj*(T-1));
  { int *n=calloc(K,sizeof(int)); for(int cb=0;cb<ncomb;cb++) for(int i=0;i<T;i++){ int c=cc[cb*T+i],e=c*nj+n[c]++; J_cb[e]=cb; J_cw[e]=pw[i]; int m=0; for(int h=0;h<T;h++) if(h!=i){ J_oc[(size_t)e*(T-1)+m]=cc[cb*T+h]; J_ow[(size_t)e*(T-1)+m]=pw[h]; m++; } } free(n); }
  A=malloc((size_t)100000*K); N=0; { FILE*f=fopen(argv[4],"r"); if(!f){perror(argv[4]);return 2;} char line[65536]; while(fgets(line,sizeof line,f)){ if(line[0]=='#'||line[0]=='\n'||line[0]=='\r') continue; char*p=line; for(int c=0;c<K;c++){ long x=strtol(p,&p,10); if(x<0||x>=V){fprintf(stderr,"bad symbol\n");return 2;} A[(size_t)N*K+c]=(uint8_t)x; } N++; } fclose(f); }
  B=malloc((size_t)N*K); cov=malloc(sizeof(uint16_t)*(size_t)ncomb*ntup); pos=malloc(sizeof(int)*(size_t)ncomb*ntup); lst=malloc(sizeof(int)*(size_t)ncomb*ntup); rebuild();
  printf("t=%d k=%d v=%d N=%d uncovered=%d T=%.3f pfocus=%.2f\n",T,K,V,N,nunc,temp,pf); fflush(stdout);
  double P[64]; for(int i=0;i<64;i++) P[i]=exp(-i/temp);
  time_t t0=time(0); long long it=0,acc=0; int best=nunc; memcpy(B,A,(size_t)N*K); long long lastRep=0; long long sum=0,cnt=0;
  for(;;){
    if(nunc==0){ save(dir); dropRow(); best=nunc; memcpy(B,A,(size_t)N*K); continue; }
    if((it&0xFFFFF)==0){ double el=difftime(time(0),t0); if(el>=secs) break; if(it-lastRep>=(1LL<<28)){ printf("[%.0fs] N=%d uncovered=%d best=%d mean=%.1f it=%lldM acc=%.4f\n",el,N,nunc,best,cnt?(double)sum/cnt:0.0,it>>20,(double)acc/it); fflush(stdout); lastRep=it; sum=cnt=0; } }
    if((it&1023)==0){ sum+=nunc; cnt++; }
    it++;
    if(rndu()<pf){ int id=lst[rndi(nunc)],cb=id/ntup,tp=id%ntup; int w[16]; for(int i=0,x=tp;i<T;i++){ w[i]=x%V; x/=V; } const int*cs=cc+cb*T;
      int want=(rnd()&7)==0?2:1; int r=-1,m1=-1,m2=-1; for(int tr=0;tr<60;tr++){ int q=rndi(N); const uint8_t*R=A+(size_t)q*K; int mis=0,a=-1,b=-1; for(int i=0;i<T;i++) if(R[cs[i]]!=w[i]){ mis++; if(a<0)a=i; else b=i; } if(mis==want){ r=q;m1=a;m2=b;break; } }
      if(r<0) continue;
      if(want==1){ int d=delta(r,cs[m1],w[m1]); if(d<=0||(d<64&&rndu()<P[d])){ apply(r,cs[m1],w[m1]); acc++; } }
      else { int o=A[(size_t)r*K+cs[m1]]; int d=delta(r,cs[m1],w[m1]); if(d>12) continue; apply(r,cs[m1],w[m1]); d+=delta(r,cs[m2],w[m2]); if(d<=0||(d<64&&rndu()<P[d])){ apply(r,cs[m2],w[m2]); acc++; } else apply(r,cs[m1],o); }
    } else { int r=rndi(N),c=rndi(K),nv=rndi(V-1); if(nv>=A[(size_t)r*K+c]) nv++; int d=delta(r,c,nv); if(d<=0||(d<64&&rndu()<P[d])){ apply(r,c,nv); acc++; } }
    if(nunc<best){ best=nunc; memcpy(B,A,(size_t)N*K); }
  }
  { char fn[512]; snprintf(fn,sizeof fn,"%s/best_N%d.txt",dir,N); FILE*f=fopen(fn,"w"); if(f){ fprintf(f,"# best partial: %d uncovered\n",best); for(int r=0;r<N;r++){ for(int c=0;c<K;c++) fprintf(f,c?" %d":"%d",B[(size_t)r*K+c]); fputc('\n',f);} fclose(f);} }
  printf("END N=%d best=%d it=%lldM\n",N,best,it>>20); return 0; }
