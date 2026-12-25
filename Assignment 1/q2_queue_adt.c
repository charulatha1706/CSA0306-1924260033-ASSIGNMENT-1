/* Q2 Tasks 1-4: Queue ADT, circular-array and linked-list implementations.
   Compile: gcc -std=c99 -Wall -Wextra q2_queue_adt.c -o q2
   Run: ./q2 ops.txt [array|list] */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CAPACITY 5
typedef struct Node { int value; struct Node *next; } Node;
typedef struct { int a[CAPACITY], front, size; } ArrayQueue;
typedef struct { Node *front,*rear; int size; } ListQueue;
static void aq_init(ArrayQueue*q){q->front=0;q->size=0;}
static int aq_enq(ArrayQueue*q,int x){if(q->size==CAPACITY)return 0;q->a[(q->front+q->size)%CAPACITY]=x;q->size++;return 1;}
static int aq_deq(ArrayQueue*q,int*x){if(!q->size)return 0;*x=q->a[q->front];q->front=(q->front+1)%CAPACITY;q->size--;return 1;}
static int aq_front(ArrayQueue*q,int*x){if(!q->size)return 0;*x=q->a[q->front];return 1;}
static int lq_enq(ListQueue*q,int x){Node*n=malloc(sizeof *n);if(!n)return 0;n->value=x;n->next=NULL;if(q->rear)q->rear->next=n;else q->front=n;q->rear=n;q->size++;return 1;}
static int lq_deq(ListQueue*q,int*x){if(!q->front)return 0;Node*n=q->front;*x=n->value;q->front=n->next;if(!q->front)q->rear=NULL;free(n);q->size--;return 1;}
static int lq_front(ListQueue*q,int*x){if(!q->front)return 0;*x=q->front->value;return 1;}
int main(int argc,char**argv){
 FILE*f=fopen(argc>1?argv[1]:"ops.txt","r"); if(!f){perror("ops.txt");return 1;}
 int use_list=argc>2&&strcmp(argv[2],"list")==0, x; char op[16]; ArrayQueue a; ListQueue l={0};
 aq_init(&a);
 while(fscanf(f,"%15s",op)==1){
  if(!strcmp(op,"ENQ")){if(fscanf(f,"%d",&x)!=1)break;int ok=use_list?lq_enq(&l,x):aq_enq(&a,x);printf("ENQ %d: %s\n",x,ok?"OK":"FULL");}
  else if(!strcmp(op,"DEQ")){int ok=use_list?lq_deq(&l,&x):aq_deq(&a,&x);if(ok)printf("DEQ: %d\n",x);else puts("DEQ: EMPTY");}
  else if(!strcmp(op,"FRONT")){int ok=use_list?lq_front(&l,&x):aq_front(&a,&x);if(ok)printf("FRONT: %d\n",x);else puts("FRONT: EMPTY");}
  else if(!strcmp(op,"SIZE")) printf("SIZE: %d\n",use_list?l.size:a.size);
  else {printf("Unknown command: %s\n",op);break;}
  if(use_list)printf("state: front=%s rear=%s size=%d\n",l.front?"node":"NULL",l.rear?"node":"NULL",l.size);
  else printf("state: front=%d rear=%d size=%d\n",a.front,(a.front+a.size)%CAPACITY,a.size);
 }
 fclose(f); while(l.front){Node*n=l.front;l.front=n->next;free(n);} return 0;
}