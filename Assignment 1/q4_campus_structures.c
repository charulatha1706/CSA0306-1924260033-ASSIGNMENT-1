/* Q4 Tasks 1-4: primitive ranges, linear structures, graph and parent-array tree */
#include <stdio.h>
#include <limits.h>
#include <float.h>
#include <stdlib.h>
#include <string.h>
typedef struct Node{char s[32];struct Node*next;}Node;
int main(void){
 printf("char=%zu short=%zu int=%zu long=%zu float=%zu double=%zu\n",sizeof(char),sizeof(short),sizeof(int),sizeof(long),sizeof(float),sizeof(double));
 printf("ranges: char [%d,%d], short [%d,%d], int [%d,%d], long [%ld,%ld]\n",CHAR_MIN,CHAR_MAX,SHRT_MIN,SHRT_MAX,INT_MIN,INT_MAX,LONG_MIN,LONG_MAX);
 printf("float range approx [%e,%e], double [%e,%e]\n",FLT_MIN,FLT_MAX,DBL_MIN,DBL_MAX);
 unsigned char uc=UCHAR_MAX; printf("unsigned char wrap: %u + 1 -> %u\n",uc,(unsigned char)(uc+1));
 unsigned int ui=UINT_MAX; printf("unsigned int wrap: %u + 1 -> %u\n",ui,ui+1u);
 const char*names[8]={"Admin","Library","Hostel","CSE","ECE","Canteen","Lab","Auditorium"};
 puts("\nArray traversal:");for(int i=0;i<8;i++)printf("%s ",names[i]);puts("");
 Node*head=NULL;for(int i=7;i>=0;i--){Node*n=malloc(sizeof *n);if(!n)return 1;strcpy(n->s,names[i]);n->next=head;head=n;}
 puts("Linked-list traversal:");for(Node*p=head;p;p=p->next)printf("%s ",p->s);puts("");
 int stack[8],top=-1;for(int i=0;i<8;i++)stack[++top]=i;printf("Stack pop order: ");while(top>=0)printf("%s ",names[stack[top--]]);puts("");
 int q[8],front=0,rear=0;for(int i=0;i<8;i++)q[rear++]=i;printf("Queue order: ");while(front<rear)printf("%s ",names[q[front++]]);puts("");
 int adj[8][8]={0};adj[0][1]=adj[1][0]=1;adj[0][2]=adj[2][0]=1;adj[1][3]=adj[3][1]=1;adj[1][4]=adj[4][1]=1;adj[2][5]=adj[5][2]=1;adj[3][6]=adj[6][3]=1;adj[3][7]=adj[7][3]=1;
 puts("Neighbours of Admin:");for(int j=0;j<8;j++)if(adj[0][j])printf("%s ",names[j]);puts("");
 int parent[8]={-1,0,0,1,1,2,3,3};puts("Children of CSE:");for(int i=0;i<8;i++)if(parent[i]==3)printf("%s ",names[i]);puts("");
 for(Node*p=head;p;){Node*n=p->next;free(p);p=n;}
 return 0;
}