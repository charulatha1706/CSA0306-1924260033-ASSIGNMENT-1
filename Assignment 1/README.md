# CSA03 Data Structures Assignment 1 (CO1) — C code
Programs are organized by question. Q1, Q2, Q4, Q5, Q6 and Q7 are single-file demonstrations.
Q3 is deliberately split into `stack.h`, `stack.c`, `main.c`, `bad.c`, and `Makefile` to demonstrate an opaque ADT.

## Compile
Use GCC with C99 warnings enabled:
```sh
gcc -std=c99 -Wall -Wextra -pedantic q1_mess_billing.c -o q1
gcc -std=c99 -Wall -Wextra -pedantic q2_queue_adt.c -o q2
gcc -std=c99 -Wall -Wextra -pedantic q4_campus_structures.c -o q4
gcc -std=c99 -Wall -Wextra -pedantic q5_arrays_sparse.c -o q5
gcc -std=c99 -Wall -Wextra -pedantic q6_recursion.c -o q6
gcc -std=c99 -Wall -Wextra -pedantic q7_performance.c -o q7
cd q3_stack_module && make
```
## Run
Run Q1 with `./q1 inputs/mess.txt`; Q2 with `./q2 inputs/ops.txt array` or `list`;
Q3 with `./q3_stack_module/replay inputs/edits.txt`; Q6 optionally accepts n; Q7 optionally accepts n.
The files in `inputs/` are small starter examples, not the full 10,000-line experiment datasets.

## Important submission note
Tasks 1–4 in each question are implementation tasks. Tasks 5–8 require written explanations, diagrams and derivations. Tasks 9–12 require experiments, actual measured outputs/tables, and in some cases screenshots. Timing, memory, compiler and sanitizer results must be collected by running on your own computer; do not submit invented measurements. This repository provides working starter implementations for the core programming concepts, but does not pretend to replace the required measured evidence or every scenario-specific experiment.
