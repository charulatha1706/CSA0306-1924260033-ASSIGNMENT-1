#include "stack.h"
int main(void){Stack*s=st_create();return (int)s->top; /* expected compile error: Stack is opaque */}