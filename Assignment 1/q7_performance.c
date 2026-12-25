/* Q7 Tasks 1-4: search/sorts, frequency counts, timing and space notes */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
static long long comparisons;
static int linear(const int*a,int n,int x){for(int i=0;i<n;i++){comparisons++;if(a[i]==x)return i;}return -1;}
static int binary(const int*a,int n,int x){int l=0,r=n-1;while(l<=r){int m=l+(r-l)/2;comparisons++;if(a[m]==x)return m;if(a[m]<x)l=m+1;else r=m-1;}return -1;}
static void insertion(int*a,int n){for(int i=1;i<n;i++){int x=a[i],j=i-1;while(j>=0){comparisons++;if(a[j]<=x)break;a[j+1]=a[j];j--;}a[j+1]=x;}}
static void selection(int*a,int n){for(int i=0;i<n-1;i++){int m=i;for(int j=i+1;j<n;j++){comparisons++;if(a[j]<a[m])m=j;}int t=a[i];a[i]=a[m];a[m]=t;}}
static void fill(int*a,int n){for(int i=0;i<n;i++)a[i]=rand();}
int main(int argc,char**argv){int n=argc>1?atoi(argv[1]):10000;if(n<1||n>1000000)return 1;int*a=malloc((size_t)n*sizeof *a),*b=malloc((size_t)n*sizeof *b);if(!a||!b)return 1;srand(7);fill(a,n);
 for(int i=0;i<n;i++){b[i]=a[i];} comparisons=0;clock_t t=clock();insertion(b,n);double ins=(double)(clock()-t)/CLOCKS_PER_SEC;
 printf("insertion n=%d comparisons=%lld time=%.6f s aux=O(1)\n",n,comparisons,ins);
 for(int i=0;i<n;i++){b[i]=a[i];} comparisons=0;t=clock();selection(b,n);double sel=(double)(clock()-t)/CLOCKS_PER_SEC;
 printf("selection n=%d comparisons=%lld time=%.6f s aux=O(1)\n",n,comparisons,sel);
 comparisons=0;int x=linear(a,n,a[n/2]);printf("linear result=%d comparisons=%lld\n",x,comparisons);
 for(int i=0;i<n;i++){b[i]=a[i];} insertion(b,n);comparisons=0;x=binary(b,n,b[n/2]);printf("binary result=%d comparisons=%lld recursive-depth=O(log n) iterative-depth=O(1)\n",x,comparisons);
 printf("input bytes=%zu, auxiliary array bytes=%zu\n",(size_t)n*sizeof *a,(size_t)n*sizeof *b);free(a);free(b);return 0;}
