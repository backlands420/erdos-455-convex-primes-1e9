// Longest sequences of primes with nondecreasing gaps (Erdos #455). usage: dp X D
#include <bits/stdc++.h>
using namespace std;
int main(int argc,char**argv){
  uint64_t X=strtoull(argv[1],0,10); int D=atoi(argv[2]); int G=D/2+1;
  vector<bool> comp(X/2+1,false);
  for(uint64_t i=3;i*i<=X;i+=2) if(!comp[i/2]) for(uint64_t j=i*i;j<=X;j+=2*i) comp[j/2]=true;
  int R=1; { vector<uint64_t> pr; for(uint64_t i=3;i<=X;i+=2) if(!comp[i/2]) pr.push_back(i);
  size_t a=0; for(size_t b=0;b<pr.size();b++){ while(pr[b]-pr[a]>(uint64_t)D) a++; R=max(R,(int)(b-a+2)); }
  fprintf(stderr,"primes %zu ring %d\n",pr.size()+1,R);
  vector<uint16_t> F((size_t)R*G); vector<uint64_t> P(R); 
  vector<uint16_t> K; K.reserve(pr.size()+2); // restricted running max per prime
  size_t n=0; size_t lo=0; int best=0; vector<uint64_t> Q(1,0);
  auto rec=[&](uint64_t q,int len){ while(best<len){best++; Q.push_back(q); printf("%d %llu\n",best,(unsigned long long)q);} };
  // prime 2
  rec(2,1);
  { uint16_t*row=&F[0]; for(int g=0;g<G;g++) row[g]=1; P[0]=2; n=1; K.push_back(1); }
  // exactness certificate: M = max over p<q-D of (K(p) - p/(D+1))
  double M=-1e18; size_t mi=0; vector<uint64_t> all; all.reserve(pr.size()+1); all.push_back(2);
  double minslack=1e18;
  size_t first=0; // absolute index of first prime >= q-D
  for(uint64_t q: pr){
    while(first<all.size() && all[first]+D<q){ M=max(M,(double)K[first]-(double)all[first]/(D+1)); first++; }
    uint16_t*row=&F[(n%R)*G];
    int cur=1, len=1, g0=0;
    if(q==3){cur=2;len=2;}
    for(size_t i=n;i-- >first;){
      uint64_t p=all[i]; if(p==2){ if(q!=3){ int g=(q-1)/2; if(g<G){ if(g>g0){fill(row+g0,row+g,cur); g0=g;} if(cur<2)cur=2; if(len<2)len=2;} } continue; }
      int g=(q-p)/2; if(g>=G) continue;
      int v=1+F[(i%R)*G+g];
      if(v>cur){ fill(row+g0,row+g,cur); g0=g; cur=v; if(v>len)len=v; }
    }
    fill(row+g0,row+G,cur);
    all.push_back(q); n++;
    rec(q,len);
    K.push_back(best);
    if(M>-1e17){ double bound=floor(M+(double)q/(D+1)); if(bound>best){fprintf(stderr,"CERT FAIL at q=%llu bound %.0f best %d\n",(unsigned long long)q,bound,best);return 1;} minslack=min(minslack,best-bound); }
  }
  fprintf(stderr,"DONE X=%llu D=%d max=%d minslack=%.0f\n",(unsigned long long)X,D,best,minslack);
  }
}
