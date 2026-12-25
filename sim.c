/* Critical bond percolation on Z^11, breadth first from 0, kept when the cluster
   reaches graph distance R.  Output: one line per kept cluster, |B(r)| for r=1..RM. */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <unistd.h>
#define D 11
#define P_C 0.04794968373
typedef unsigned __int128 u128;
static uint64_t s[2];
static inline uint64_t rnd(void){uint64_t a=s[0],b=s[1],r=a+b;b^=a;s[0]=((a<<55)|(a>>9))^b^(b<<14);s[1]=(b<<36)|(b>>28);return r;}
#define HB 23
static u128 *tab; static uint32_t *used; static size_t nused;
static inline size_t h(u128 k){uint64_t x=(uint64_t)k*0x9E3779B97F4A7C15ULL^(uint64_t)(k>>64)*0xC2B2AE3D27D4EB4FULL;return x>>(64-HB);}
static int find(u128 k,size_t *slot){size_t i=h(k);while(tab[i]){if(tab[i]==k)return 1;i=(i+1)&((1<<HB)-1);}*slot=i;return 0;}
int main(int argc,char**argv){
  int R=atoi(argv[1]),RM=atoi(argv[2]),N=atoi(argv[3]);
  s[0]=0x1234567ULL*(uint64_t)atoi(argv[4])+99991;s[1]=0xABCDEF123ULL^(uint64_t)atoi(argv[4]);for(int i=0;i<64;i++)rnd();
  tab=calloc((size_t)1<<HB,sizeof(u128));used=malloc(sizeof(uint32_t)<<HB);
  u128 *q=malloc(sizeof(u128)<<23);long *Z=malloc(sizeof(long)*(R+2));
  uint64_t thr=(uint64_t)(P_C*18446744073709551616.0);
  u128 step[D],origin=0;for(int i=0;i<D;i++){step[i]=(u128)1<<(11*i);origin+=(u128)1024<<(11*i);}
  long tried=0;
  for(int got=0;got<N;){
    if(access("STOP",0)==0)break;tried++;size_t sl;nused=0;find(origin,&sl);tab[sl]=origin;used[nused++]=sl;q[0]=origin;
    size_t head=0,tail=1,level=1;int d=0;Z[0]=1;
    while(d<R){
      while(head<level){u128 v=q[head++];
        for(int i=0;i<2*D;i++){
          u128 u=(i&1)?v-step[i>>1]:v+step[i>>1];
          if(rnd()>=thr)continue;
          if(!find(u,&sl)){tab[sl]=u;used[nused++]=sl;q[tail++]=u;
            if(tail>=((size_t)1<<23)-64){fprintf(stderr,"queue full\n");exit(1);}}
        }}
      if(tail==level)break;
      level=tail;Z[++d]=tail;
    }
    if(d==R){got++;for(int r=1;r<=RM;r++)printf("%ld%c",Z[r],r<RM?' ':'\n');fflush(stdout);}
    for(size_t i=0;i<nused;i++)tab[used[i]]=0;
  }
  fprintf(stderr,"tried %ld kept %d\n",tried,N);
  return 0;
}
