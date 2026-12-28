// Exact counts #{1<=n<=N: gcd(n,floor(n^{1/p}))=1}, p=3,4,5.
// Block t>=1: floor(n^{1/p})=t iff t^p<=n<(t+1)^p (n=1 gives t=1).
// Count in [L,R] coprime to t by Mobius over distinct prime factors of t:
//   sum_{d|rad(t)} mu(d) (floor(R/d)-floor((L-1)/d)).
// All arithmetic exact in unsigned __int128 (N<=10^35 < 2^127).
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <math.h>
#include <time.h>
typedef unsigned __int128 u128;
typedef __int128 i128;
static void print_u128(FILE*f,u128 x){char b[64];int i=0;if(!x){fputc('0',f);return;}
 while(x){b[i++]='0'+(int)(x%10);x/=10;}while(i)fputc(b[--i],f);}
static u128 pow_u128(uint64_t a,int e){u128 r=1;while(e--)r*=a;return r;}
static int *spf;
static uint64_t fnv=1469598103934665603ULL;
static void fnv_u128(u128 x){for(int i=0;i<16;i++){fnv^=(uint64_t)(x&0xff);fnv*=1099511628211ULL;x>>=8;}}
// count n in [L,R] with gcd(n,t)=1
static u128 count_coprime(u128 L,u128 R,int t){
 if(R<L)return 0;
 int pr[8],k=0,x=t;
 while(x>1){int q=spf[x];pr[k++]=q;while(x%q==0)x/=q;}
 i128 s=0;
 for(int mask=0;mask<(1<<k);mask++){
   uint64_t d=1;int bits=0;
   for(int i=0;i<k;i++)if(mask>>i&1){d*=pr[i];bits++;}
   u128 c=R/d-(L-1)/d;
   if(bits&1)s-=(i128)c;else s+=(i128)c;
 }
 if(s<0){fprintf(stderr,"negative block t=%d\n",t);exit(1);}
 return (u128)s;
}
int main(int argc,char**argv){
 int Tmax=argc>1?atoi(argv[1]):1000000;
 if(Tmax>10000000){fprintf(stderr,"Tmax<=10000000\n");return 1;}
 spf=calloc(Tmax+2,sizeof(int));
 for(int i=2;i<=Tmax;i++)if(!spf[i]){spf[i]=i;if((int64_t)i*i<=Tmax)for(int j=i*i;j<=Tmax;j+=i)if(!spf[j])spf[j]=i;}
 spf[1]=1;
 const double dens=6.0/(M_PI*M_PI);
 for(int p=3;p<=5;p++){
   fnv=1469598103934665603ULL;
   u128 total=0; int ck=1; u128 next=10;
   struct timespec ts0,ts1;clock_gettime(CLOCK_MONOTONIC,&ts0);
   for(int t=1;t<=Tmax;t++){
     u128 L=pow_u128(t,p), R=pow_u128(t+1,p)-1;
     // checkpoints inside this block
     while(next<=R){
       u128 part=total+count_coprime(L,next,t);
       printf("p=%d alpha=1/%d N=10^%d count=",p,p,ck);print_u128(stdout,part);
       long double ratio=(long double)part/(long double)next;
       printf(" ratio=%.15Lf dev=%+.3Le\n",ratio,ratio-(long double)dens);
       fflush(stdout); ck++; next*=10;
     }
     u128 c=count_coprime(L,R,t);
     total+=c; fnv_u128(c);
     if(t==720720||t==999983||t==9999999||t==10000000){
       printf("p=%d sample_block t=%d L=",p,t);print_u128(stdout,L);
       printf(" R=");print_u128(stdout,R);printf(" block_count=");print_u128(stdout,c);printf("\n");fflush(stdout);
     }
   }
   clock_gettime(CLOCK_MONOTONIC,&ts1);
   double sec=(ts1.tv_sec-ts0.tv_sec)+1e-9*(ts1.tv_nsec-ts0.tv_nsec);
   printf("p=%d DONE Tmax=%d Nmax=",p,Tmax);print_u128(stdout,pow_u128(Tmax+1,p)-1);
   printf(" total_below_next_block=");print_u128(stdout,total);
   printf(" block_fnv1a64=%016llx cpu_wall=%.2fs\n",(unsigned long long)fnv,sec);
   fflush(stdout);
 }
 return 0;
}
