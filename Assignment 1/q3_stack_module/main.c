#include "stack.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int main(int argc,char**argv){FILE*f=fopen(argc>1?argv[1]:"edits.txt","r");if(!f){perror("edits.txt");return 1;}Stack*s=st_create();if(!s){fclose(f);return 1;}char line[128];long pushes=0,pops=0,actions=0;int v;
while(fgets(line,sizeof line,f)){if(line[0]=='U'){int count=0;sscanf(line+1,"%d",&count);while(count-->0&&st_pop(s,&v)==STACK_OK)pops++;}else if(sscanf(line,"%d",&v)==1){if(st_push(s,v)==STACK_OK)pushes++;}actions++;if(actions%1000==0){if(st_peek(s,&v)==STACK_OK)printf("action=%ld size=%zu top=%d\n",actions,st_size(s),v);else printf("action=%ld size=0 top=EMPTY\n",actions);}}
printf("pushes=%ld successful_pops=%ld final_size=%zu\n",pushes,pops,st_size(s));fclose(f);st_destroy(s);return 0;}
