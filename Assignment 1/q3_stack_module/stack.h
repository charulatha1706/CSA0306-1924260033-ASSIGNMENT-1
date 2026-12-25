#ifndef STACK_H
#define STACK_H
#include <stddef.h>
typedef struct Stack Stack;
typedef enum { STACK_OK=0, STACK_EMPTY, STACK_NOMEM, STACK_INVALID } StackStatus;
Stack *st_create(void);
void st_destroy(Stack *s);
StackStatus st_push(Stack *s,int value);
StackStatus st_pop(Stack *s,int *value);
StackStatus st_peek(const Stack *s,int *value);
size_t st_size(const Stack *s);
int st_is_empty(const Stack *s);
#endif
