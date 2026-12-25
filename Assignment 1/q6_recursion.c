/* Q6 Tasks 1-4: recursive algorithms, Fibonacci variants, Hanoi, tail recursion */
#include <stdio.h>
#include <stdlib.h>
static unsigned long long calls;
static unsigned long long fact(unsigned int n){calls++;return n<2?1:n*fact(n-1);}
static unsigned gcd(unsigned a,unsigned b){return b?gcd(b,a%b):a;}
static long long power(long long x,unsigned n){if(!n)return 1;long long h=power(x,n/2);return n%2?h*h*x:h*h;}
static int bsearch_rec(const int*a,int lo,int hi,int x){if(lo>hi)return -1;int m=lo+(hi-lo)/2;if(a[m]==x)return m;return x<a[m]?bsearch_rec(a,lo,m-1,x):bsearch_rec(a,m+1,hi,x);}
static unsigned long long fib_plain(unsigned n){calls++;return n<2?n:fib_plain(n-1)+fib_plain(n-2);}
static unsigned long long memo[1000];static unsigned char seen[1000];
static unsigned long long fib_memo(unsigned n){calls++;if(n<2)return n;if(seen[n])return memo[n];seen[n]=1;return memo[n]=fib_memo(n-1)+fib_memo(n-2);}
static unsigned long long fib_iter(unsigned n){unsigned long long a=0,b=1;for(unsigned i=0;i<n;i++){unsigned long long t=a+b;a=b;b=t;}return a;}
static void hanoi(int n,char from,char aux,char to,unsigned long long*m){if(n==0)return;hanoi(n-1,from,to,aux,m);if(n<=4)printf("%c -> %c\n",from,to);(*m)++;hanoi(n-1,aux,from,to,m);}
static unsigned long long fact_tail(unsigned n,unsigned long long acc){return n<2?acc:fact_tail(n-1,acc*n);}
static unsigned long long fact_loop(unsigned n){unsigned long long x=1;for(unsigned i=2;i<=n;i++)x*=i;return x;}
int main(int argc,char**argv){unsigned n=argc>1?(unsigned)strtoul(argv[1],NULL,10):5;
 calls=0;printf("factorial(%u)=%llu calls=%llu\n",n,fact(n),calls);
 printf("gcd(48,18)=%u power(2,10)=%lld\n",gcd(48,18),power(2,10));
 int a[]={1,3,5,7,9,11};printf("binary search 7 -> %d\n",bsearch_rec(a,0,5,7));
 calls=0;printf("fib plain(%u)=%llu calls=%llu\n",n,fib_plain(n),calls);
 calls=0;printf("fib memo(%u)=%llu calls=%llu\n",n,fib_memo(n),calls);
 printf("fib iterative(%u)=%llu\n",n,fib_iter(n));
 unsigned long long moves=0;puts("Hanoi moves (printed only for n<=4):");hanoi(n,'A','B','C',&moves);printf("move count=%llu\n",moves);
 printf("tail factorial=%llu; iterative factorial=%llu\n",fact_tail(n,1),fact_loop(n));return 0;}
