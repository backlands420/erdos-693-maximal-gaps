// Max gap in B_{n,k} = { b in [n, n^k] : b has a divisor d with n < d < 2n }.
// Usage: gap693 NMIN NMAX K   -> prints "n a(n) s(n)" (s = smaller element of first maximal pair)
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <omp.h>
int main(int argc,char**argv){
  long nmin=atol(argv[1]), nmax=atol(argv[2]); int K=atoi(argv[3]);
  long cnt=nmax-nmin+1; long *A=calloc(cnt,sizeof(long)), *S=calloc(cnt,sizeof(long));
  #pragma omp parallel for schedule(dynamic,1)
  for(long n=nmax;n>=nmin;n--){
    unsigned long long hi=1; for(int i=0;i<K;i++) hi*=n;      // n^K
    unsigned long long lo=n, len=hi-lo+1, W=(len+63)/64;
    uint64_t *bits=calloc(W,8);
    for(unsigned long long d=n+1; d<2*(unsigned long long)n; d++){
      unsigned long long m=d; // first multiple of d that is >= n is d itself (d>n)
      for(; m<=hi; m+=d){ unsigned long long o=m-lo; bits[o>>6]|=1ULL<<(o&63); }
    }
    long long prev=-1, best=-1, bs=-1;
    for(unsigned long long w=0; w<W; w++){ uint64_t x=bits[w];
      while(x){ int t=__builtin_ctzll(x); x&=x-1; long long pos=(long long)(w*64+t)+lo;
        if(prev>=0 && pos-prev>best){best=pos-prev; bs=prev;} prev=pos; } }
    free(bits); A[n-nmin]=best; S[n-nmin]=bs;
  }
  for(long n=nmin;n<=nmax;n++) printf("%ld %ld %ld\n",n,A[n-nmin],S[n-nmin]);
}
