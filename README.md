# push_swap

> *This project was created as part of the 42 São Paulo curriculum by [rafcrist](https://github.com/RegulusRK) and [adrianda](https://github.com/devadrianoabner).*

## Description

`push_swap` is an algorithmic project written in C whose goal is to sort a sequence of integers using only two stacks and a restricted set of operations.

Instead of simply sorting an array, the program must determine an efficient sequence of stack operations such as:

* `sa`, `sb`, `ss`
* `pa`, `pb`
* `ra`, `rb`, `rr`
* `rra`, `rrb`, `rrr`

The challenge is not only to produce the correct result, but to do so while keeping the number of operations as low as possible.

For me, `push_swap` was the point in the 42 curriculum where algorithm design became much more concrete. Previous projects focused heavily on understanding C, memory, file descriptors and recreating existing behavior. Here, the main question became:

**How do I choose and structure an algorithm according to the characteristics of the input?**

---

## What This Project Implements

Instead of relying on a single sorting strategy, our implementation supports different algorithms with different complexity characteristics:

| Strategy | Algorithm                 | Complexity       |
| -------- | ------------------------- | ---------------- |
| Simple   | Turk Sort adaptation      | `O(n²)`          |
| Medium   | Chunk Sort + cost engine  | `O(n√n)`         |
| Complex  | Binary Radix Sort         | `O(n log n)`     |
| Adaptive | Disorder-based dispatcher | Depends on input |

The program can automatically analyze the input and select a strategy or allow the strategy to be explicitly selected through command-line flags.

---

## Build

The project is compiled using `cc` with the mandatory 42 flags:

```bash
-Wall -Wextra -Werror
```

Compile with:

```bash
make
```

Clean object files:

```bash
make clean
```

Remove object files and the executable:

```bash
make fclean
```

Recompile everything:

```bash
make re
```

---

## Usage

Basic usage:

```bash
./push_swap 2 1 3 6 5 8
```

The program prints the sequence of operations required to sort stack `a`.

Example:

```text
pb
sa
ra
pa
```

If the input is already sorted, the program produces no sorting operations.

---

## Input Validation

The parser validates the input before the sorting process begins.

It handles cases such as:

* duplicated integers;
* non-numeric values;
* values outside the signed integer range;
* malformed arguments;
* optional strategy flags;
* multiple numeric arguments.

Invalid input results in:

```text
Error
```

being written to `stderr`.

Input validation was treated as a separate responsibility from the sorting algorithms so that invalid data never reaches the algorithmic layer.

---

# Sorting Strategies

## Simple — `O(n²)`

```bash
./push_swap --simple 4 2 5 1 3
```

The Simple strategy is based on a **Turk Sort adaptation**.

Each node is analyzed according to the cost required to move it into its correct position.

The algorithm evaluates factors such as:

* current position;
* target position;
* rotations required in stack `a`;
* rotations required in stack `b`;
* opportunities to combine rotations with `rr` or `rrr`.

The cheapest candidate is then moved.

This strategy is particularly useful for smaller stacks and inputs where a cost-based approach can produce compact operation sequences.

---

## Medium — `O(n√n)`

```bash
./push_swap --medium 4 2 5 1 3
```

The Medium strategy combines **Chunk Sort** with the cost-based logic used by the Turk implementation.

The elements are first normalized into ranks and divided into approximately `√n` groups.

Elements belonging to the current chunk are gradually transferred from stack `a` to stack `b`.

Once the partitioning phase is complete, the shared cost engine is used while reconstructing stack `a`.

This gives the project a middle ground between the more expensive cost-based strategy and Radix Sort.

---

## Complex — `O(n log n)`

```bash
./push_swap --complex 4 2 5 1 3
```

The Complex strategy uses an adaptation of **LSD Binary Radix Sort**.

Before sorting, the original integer values are converted into sequential ranks:

```text
Original:

-30   500   7   100

Ranks:

  0     3   1     2
```

Working with ranks provides two important benefits:

1. the original magnitude and sign of the integers no longer matter;
2. Radix only needs enough bits to represent values between `0` and `n - 1`.

Each bit is then inspected using bitwise operations.

Conceptually:

```c
(rank >> bit) & 1
```

If the bit is `0`, the element is pushed to stack `b`.

If the bit is `1`, stack `a` is rotated.

After each pass, the elements in `b` are pushed back to `a`.

Repeating this process for every required bit produces a sorted stack.

---

# Adaptive Strategy

The default behavior of the project is the **Adaptive strategy**:

```bash
./push_swap --adaptive 4 2 5 1 3
```

or simply:

```bash
./push_swap 4 2 5 1 3
```

Before sorting begins, the program calculates how disordered the input is.

The disorder metric is normalized between:

```text
0.0 → completely ordered
1.0 → highly disordered
```

The dispatcher then selects an algorithm according to the result:

```text
disorder < 0.20
        ↓
     SIMPLE

0.20 <= disorder < 0.50
        ↓
     MEDIUM

disorder >= 0.50
        ↓
     COMPLEX
```

This was one of the most interesting parts of the project for me because it changed the problem from simply implementing algorithms into **deciding when an algorithm should be used**.

---

# Benchmark Mode

The project also includes a benchmark mode:

```bash
./push_swap --bench --adaptive 4 67 3 87 23
```

Benchmark information is written to `stderr`, keeping it separated from the actual Push_swap operations written to `stdout`.

The benchmark system allows the implementation to inspect information such as:

* calculated disorder;
* selected strategy;
* expected complexity class;
* total number of operations;
* operation distribution.

This became especially useful while comparing different strategies and testing whether changes actually improved the program instead of only making the code appear more optimized.

---

# Architecture

One of our priorities during development was avoiding a monolithic Push_swap implementation.

The project is separated by responsibility:

```text
.
├── Makefile
├── include/
│   └── push_swap.h
├── lib_ft/
└── src/
    ├── main.c
    │
    ├── algorithms/
    │   ├── common/
    │   ├── simple/
    │   ├── medium/
    │   └── complex/
    │
    ├── error/
    ├── init/
    ├── metrics/
    ├── operations/
    ├── parse/
    ├── stack/
    └── strategy/
```

### `parse/`

Responsible for interpreting and validating command-line arguments.

This includes:

* numeric validation;
* duplicate detection;
* integer range validation;
* strategy flag detection.

### `stack/`

Contains the linked-list logic used to represent the stacks.

Responsibilities include:

* building stacks;
* inspecting nodes;
* assigning and retrieving ranks;
* managing stack memory;
* safely freeing allocated structures.

### `operations/`

Contains the mandatory Push_swap instruction set.

Each operation is isolated from the algorithms themselves:

```text
sa  sb  ss

pa  pb

ra  rb  rr

rra rrb rrr
```

This makes the algorithmic code responsible for deciding **what should happen**, while the operation layer is responsible for **performing it**.

### `algorithms/common/`

Contains reusable algorithmic logic.

The cost engine used by the Turk-based strategies lives here instead of being duplicated between algorithms.

It includes concepts such as:

* node positioning;
* target positioning;
* movement cost;
* combined rotations;
* cheapest-node selection;
* returning nodes to stack `a`.

### `algorithms/simple/`

Contains the Turk-based `O(n²)` strategy.

### `algorithms/medium/`

Contains the Chunk-based `O(n√n)` strategy while reusing parts of the common cost engine.

### `algorithms/complex/`

Contains the Binary Radix `O(n log n)` implementation.

Unlike the Turk-based algorithms, Radix is primarily driven by rank normalization and bitwise operations, so it remains largely independent from the common movement-cost engine.

### `metrics/`

Contains the analytical side of the project:

* disorder calculation;
* benchmark information;
* operation counting.

### `strategy/`

Acts as the dispatcher between the algorithms.

It receives the input characteristics and determines which sorting strategy should run.

---

# Technical Decisions

## Rank Normalization

Raw integers are converted into sequential ranks before algorithms that benefit from normalized values are executed.

For example:

```text
Input:

42  -100  7  999  0

Ranks:

3     0   2   4   1
```

The ordering information remains identical while the values become significantly easier to manipulate algorithmically.

---

## Shared Cost Engine

Rather than duplicating the Turk movement logic, the project places reusable calculations in a common module.

This allows multiple strategies to use concepts such as:

```text
position
+
target position
+
rotation cost
+
combined movement
=
candidate cost
```

This decision made the architecture considerably easier to maintain as new strategies were introduced.

---

## Memory Management

Because stacks are represented dynamically, pointer ownership and cleanup were important throughout the project.

All allocated structures are released when no longer required, including error paths.

One particularly useful debugging lesson came from operations that modify the head of a stack.

Repeated `pb` operations, for example, can easily lead to stale or lost head references when the pointer lifecycle is misunderstood.

Tracking this kind of problem reinforced something that has appeared repeatedly throughout my 42 projects:

**in C, understanding who owns a pointer is often more important than understanding the individual line that crashed.**

---

# Git Workflow

This project was developed collaboratively, so we deliberately avoided working directly on `main`.

Development was divided into focused branches.

Examples from the repository history include:

```text
feat/argv-formats
feat/benchmark
feat/complex
feat/disorder-metric
feat/error-cleanup
feat/medium
feat/operations
feat/parser-validation
feat/simple
feat/stack-a
feat/strategy-dispatch

refactor/parser-flags

fix/norminette
fix/removed-tail-dependencies
```

We also used **Conventional Commits** to make the history easier to understand.

Typical commit categories included:

```text
feat:
fix:
refactor:
```

The goal was for a commit to explain not only that something changed, but **why that change existed**.

---

# Collaboration

`push_swap` was developed together with [adrianda](https://github.com/devadrianoabner).

Unlike my previous individual 42 projects, working on Push_swap required us to think much more deliberately about:

* dividing responsibilities;
* avoiding conflicting changes;
* communicating technical decisions;
* structuring branches;
* documenting progress;
* integrating independently developed features.

We used a Kanban-style workflow through Trello to organize tasks and keep the development process visible.

The project board can be found here:

[Push_swap Trello Board](https://trello.com/b/hEQeEnAV)

One thing I found particularly valuable was how much technical communication happened indirectly through good task descriptions, branches and commit messages.

That made the repository itself part of the communication process instead of treating Git only as a place to upload finished code.

---

# Testing & Debugging

A large part of the project was not writing new algorithms, but trying to break what we already had.

The implementation was tested against scenarios including:

* no arguments;
* a single integer;
* already sorted inputs;
* reverse-sorted inputs;
* very small stacks;
* large stacks;
* negative integers;
* `INT_MIN`;
* `INT_MAX`;
* duplicate values;
* malformed arguments;
* different argument formats;
* strategy flags;
* benchmark mode;
* repeated executions;
* Norminette requirements;
* Makefile rules;
* Push_swap checker validation.

Testing also helped expose bugs that were difficult to notice through normal execution, particularly around pointer state, parsing and operations involving very small stacks.

One lesson from the final stages of this project was that:

**a sorting algorithm being logically correct does not automatically mean the program around it is correct.**

Parsing, memory, stack operations, edge cases and output behavior are just as important as the algorithm itself.

---

# AI-Assisted Learning

AI tools were used during the development process as a learning, debugging and review tool.

Some of the areas where they were useful included:

### Bitwise reasoning

Understanding expressions used by Radix Sort such as:

```c
(rank >> bit) & 1
```

and reasoning about how individual bits determine stack operations.

### Algorithm discussion

Comparing different approaches for Simple, Medium and Complex strategies and reasoning about their complexity trade-offs.

### Mathematical reasoning

Exploring ways of calculating values such as approximately `√n` without depending on unnecessary external libraries.

### Pointer debugging

Tracing stack-head changes and ownership problems during operations such as consecutive pushes.

### Testing

Generating unusual and adversarial inputs helped expose assumptions that were easy to miss when testing only manually chosen examples.

### Code review

AI was also useful as an additional review layer for:

* suspicious pointer behavior;
* duplicated logic;
* architecture;
* edge cases;
* possible leaks;
* inconsistent validation.

The important part of this process for me was not treating an AI-generated answer as proof that the implementation was correct.

I still needed to understand the behavior, reproduce the problem, test the proposed reasoning and be able to explain the resulting code.

That distinction became especially important in a project centered around algorithms.

---

# What I Learned

`push_swap` ended up teaching me considerably more than how to sort numbers.

It gave me practical experience with:

* linked lists;
* pointer manipulation;
* memory ownership;
* input parsing;
* defensive validation;
* algorithmic complexity;
* cost-based algorithms;
* partitioning strategies;
* binary Radix Sort;
* bitwise operations;
* rank normalization;
* dynamic strategy selection;
* benchmarking;
* modular C architecture;
* debugging larger C programs;
* Git branching workflows;
* Conventional Commits;
* collaborative development.

More importantly, it changed how I approach projects.

With earlier 42 projects it was sometimes tempting to start implementing as soon as I understood the basic idea.

Push_swap made the cost of doing that much more obvious.

Reading the subject carefully, understanding the constraints, designing the architecture and thinking about how the program would be tested saved considerably more time than immediately writing code.

---

# Previous 42 Projects

This project builds on concepts I learned throughout the first stages of the 42 curriculum.

### Libft

My implementation of a custom C library containing recreated libc functions, utilities and linked-list functions.

[RegulusRK/libft](https://github.com/RegulusRK/libft)

### ft_printf

My implementation of a simplified version of `printf`, focused on variadic functions and formatted output.

[RegulusRK/ft_printf](https://github.com/RegulusRK/ft_printf)

### get_next_line

My implementation of a function capable of reading a file descriptor one line at a time while managing buffered data.

[RegulusRK/get_next_line](https://github.com/RegulusRK/get_next_line)

---

## Authors

**Rafael — `rafcrist`**
GitHub: [@RegulusRK](https://github.com/RegulusRK)

**Adriano — `adrianda`**
GitHub: [@devadrianoabner](https://github.com/devadrianoabner)

---

*42 São Paulo — Push_swap*
