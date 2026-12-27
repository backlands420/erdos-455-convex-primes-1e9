// Independent program for Erdos #455: layer-by-layer DP, no gap cap.
// g_k(q) = smallest last gap of a k-term prime chain with nondecreasing gaps ending at q.
// g_{k+1}(q) = q - max{ p < q : p + g_k(p) <= q }.  usage: layer X
#include <bits/stdc++.h>
using namespace std;
int main(int argc,char**argv){
  uint32_t X=strtoul(argv[1],0,10);
  vector<uint64_t> bit(X/64+2,0); for(uint64_t i=2;i<=X;i++) bit[i/64]|=1ULL<<(i%64);
  for(uint64_t i=2;i*i<=X;i++) if(bit[i/64]>>(i%64)&1) for(uint64_t j=i*i;j<=X;j+=i) bit[j/64]&=~(1ULL<<(j%64));
  vector<uint32_t> rank(X/64+2,0); vector<uint32_t> pr;
  for(size_t w=0;w<bit.size();w++){ rank[w]=pr.size(); uint64_t b=bit[w]; while(b){pr.push_back(w*64+__builtin_ctzll(b)); b&=b-1;} }
  size_t n=pr.size(); auto idx=[&](uint32_t x){ // index of first prime >= x
     return rank[x/64]+__builtin_popcountll(bit[x/64]&((1ULL<<(x%64))-1)); };
  const uint32_t INF=UINT32_MAX;
  vector<uint32_t> g(n,0), act(n,0);   // k=1: every prime, last gap 0
  size_t first=0; int k=1; printf("1 2\n");
  while(true){
    for(size_t i=first;i<n;i++) act[i]=0;
    for(size_t i=first;i<n;i++){ if(g[i]==INF) continue; uint64_t t=(uint64_t)pr[i]+max<uint32_t>(g[i],1); if(t>X) continue; size_t j=idx(t); if(j<n && act[j]<pr[i]) act[j]=pr[i]; }
    uint32_t m=0; size_t nf=n;
    for(size_t i=first;i<n;i++){ m=max(m,act[i]); if(m){ g[i]=pr[i]-m; if(nf==n) nf=i; } else g[i]=INF; }
    if(nf==n) break;
    first=nf; k++; printf("%d %u\n",k,pr[first]); if(k%500==0) fflush(stdout);
  }
  fprintf(stderr,"DONE X=%u max length %d\n",X,k);
}
