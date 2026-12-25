#include "stack.h"
#include <stdlib.h>
struct Stack { int *data; size_t top,capacity; };
Stack *st_create(void){Stack*s=malloc(sizeof *s);if(!s)return NULL;s->data=malloc(4*sizeof *s->data);if(!s->data){free(s);return NULL;}s->top=0;s->capacity=4;return s;}
void st_destroy(Stack*s){if(s){free(s->data);free(s);}}
StackStatus st_push(Stack*s,int v){if(!s)return STACK_INVALID;if(s->top==s->capacity){size_t c=s->capacity*2;int*p=realloc(s->data,c*sizeof *p);if(!p)return STACK_NOMEM;s->data=p;s->capacity=c;}s->data[s->top++]=v;return STACK_OK;}
StackStatus st_pop(Stack*s,int*v){if(!s||!v)return STACK_INVALID;if(!s->top)return STACK_EMPTY;*v=s->data[--s->top];return STACK_OK;}
StackStatus st_peek(const Stack*s,int*v){if(!s||!v)return STACK_INVALID;if(!s->top)return STACK_EMPTY;*v=s->data[s->top-1];return STACK_OK;}
size_t st_size(const Stack*s){return s?s->top:0;}
int st_is_empty(const Stack*s){return !s||s->top==0;}
