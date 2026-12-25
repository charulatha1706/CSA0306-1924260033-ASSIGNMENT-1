/* Q5 Tasks 1-4: 1-D operations, 2-D matrix, address formulas, sparse triplets */
#include <stdio.h>
#include <stdlib.h>
typedef struct{int r,c,v;}Term;
static int insert(int*a,int*n,int cap,int pos,int x,int*sh){if(*n>=cap||pos<0||pos>*n)return 0;*sh=*n-pos;for(int i=*n;i>pos;i--)a[i]=a[i-1];a[pos]=x;(*n)++;return 1;}
static int delete_at(int*a,int*n,int pos,int*sh){if(pos<0||pos>=*n)return 0;*sh=*n-pos-1;for(int i=pos;i<*n-1;i++)a[i]=a[i+1];(*n)--;return 1;}
static void transpose(const Term in[],Term out[],int t,int rows,int cols){(void)rows;int k=0;for(int c=0;c<cols;c++)for(int i=0;i<t;i++)if(in[i].c==c){out[k].r=in[i].c;out[k].c=in[i].r;out[k++].v=in[i].v;}}
int main(void){
 int a[100]={10,20,30,40,50},n=5,sh;insert(a,&n,100,2,25,&sh);printf("insert shifts=%d: ",sh);for(int i=0;i<n;i++)printf("%d ",a[i]);puts("");
 delete_at(a,&n,1,&sh);printf("delete shifts=%d: ",sh);for(int i=0;i<n;i++)printf("%d ",a[i]);puts("");
 int key=40,found=-1;for(int i=0;i<n;i++)if(a[i]==key){found=i;break;}printf("linear search %d -> %d\n",key,found);
 for(int i=0,j=n-1;i<j;i++,j--){int t=a[i];a[i]=a[j];a[j]=t;}printf("reversed: ");for(int i=0;i<n;i++)printf("%d ",a[i]);puts("");
 int R=3,C=4,m[3][4]={{1,0,2,0},{0,3,0,0},{4,0,0,5}};
 puts("row totals / column totals:");for(int i=0;i<R;i++){int s=0;for(int j=0;j<C;j++)s+=m[i][j];printf("row %d=%d\n",i,s);}
 for(int j=0;j<C;j++){int s=0;for(int i=0;i<R;i++)s+=m[i][j];printf("col %d=%d\n",j,s);}
 puts("transpose:");for(int j=0;j<C;j++){for(int i=0;i<R;i++)printf("%d ",m[i][j]);puts("");}
 int base=(int)(size_t)&m[0][0]; (void)base;
 printf("row-major offset [1][2] = %zu bytes\n",((size_t)1*C+2)*sizeof(int));
 printf("column-major offset [1][2] = %zu bytes\n",((size_t)2*R+1)*sizeof(int));
 Term t[12],tr[12];int z=0;for(int i=0;i<R;i++)for(int j=0;j<C;j++)if(m[i][j])t[z++]=(Term){i,j,m[i][j]};
 transpose(t,tr,z,R,C);printf("triplets (row col value), count=%d:\n",z);for(int i=0;i<z;i++)printf("%d %d %d\n",t[i].r,t[i].c,t[i].v);
 puts("transposed triplets:");for(int i=0;i<z;i++)printf("%d %d %d\n",tr[i].r,tr[i].c,tr[i].v);
 return 0;
}