// Segmented version: max gap in B_{n,k} = { b in [n, n^k] : exists d, n<d<2n, d | b }.
// Usage: gap693s NMIN NMAX K  -> lines "n a(n) s(n)" printed (and flushed) as each n completes.
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <omp.h>
#define SEG (1ULL<<21)   /* bits per segment: 256 KB, fits in L2 */
int main(int argc,char**argv){
  long nmin=atol(argv[1]), nmax=atol(argv[2]); int K=atoi(argv[3]);
  #pragma omp parallel for schedule(dynamic,1)
  for(long n=nmax;n>=nmin;n--){
    unsigned long long hi=1; for(int i=0;i<K;i++) hi*=n;
    unsigned long long lo=n;
    long nd=n-1; unsigned long long *nxt=malloc(nd*8);
    for(long i=0;i<nd;i++) nxt[i]=n+1+i;          // first multiple >= lo of d=n+1+i is d itself
    uint64_t *bits=malloc(SEG/8);
    long long prev=-1,best=-1,bs=-1;
    for(unsigned long long base=lo; base<=hi; base+=SEG){
      unsigned long long top=base+SEG-1; if(top>hi) top=hi;
      memset(bits,0,SEG/8);
      for(long i=0;i<nd;i++){ unsigned long long d=n+1+i, m=nxt[i];
        for(; m<=top; m+=d){ unsigned long long o=m-base; bits[o>>6]|=1ULL<<(o&63); }
        nxt[i]=m; }
      unsigned long long W=(top-base)/64+1;
      for(unsigned long long w=0;w<W;w++){ uint64_t x=bits[w];
        while(x){ int t=__builtin_ctzll(x); x&=x-1; long long pos=(long long)(base+w*64+t);
          if(prev>=0 && pos-prev>best){best=pos-prev;bs=prev;} prev=pos; } }
    }
    free(bits); free(nxt);
    #pragma omp critical
    { printf("%ld %lld %lld\n",n,best,bs); fflush(stdout); }
  }
}
