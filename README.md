<big>*This project has been created as part of the 42 curriculum by rafcrist and adrianda*</big>

## Description

`push_swap` is an algorithmic project that requires sorting data on a stack, with a limited set of instructions, using the lowest possible number of actions. 

Unlike simple sorting exercises, this project explores algorithmic complexity in a highly concrete way. Armed with only two stacks (`a` and `b`) and a handful of awkwardly limited moves (like `sa`, `pb`, `ra`, `rra`), the challenge is to write a C program that calculates and displays the optimal sequence of operations to sort the integers provided as arguments.

<small>*Because Swap_push doesn’t feel as natural*</small>
<small>*By: École 42 (São Paulo)*</small>

### The Journey & Challenges

Starting projects at 42 is always a challenge. However, after completing [libft](https://github.com/devadrianoabner/lib_ft), [ft_printf](https://github.com/devadrianoabner/ft_printf), and [Get Next Line](https://github.com/devadrianoabner/get_next_line), the beginning of `push_swap` felt a bit smoother. 

It might sound trivial, but actually reading the subject (the official PDF) is incredibly important. When we start the curriculum, the peer-to-peer environment allows us to chat and begin projects based on "good gossip" without fully reading the requirements. I, like many peers, started and finished projects like `printf` without reading the entire subject. But with `push_swap`, I realized how rich the PDF is, providing essential nuances that word-of-mouth simply misses. I learned that our habit of seeking shortcuts often deprives us of crucial information, ultimately putting us on much longer paths. Let this be a lesson for the future.

Beyond this initial friction, the mathematical complexity of `push_swap` is remarkable. Trying to build an optimal sorting algorithm from scratch, relying solely on raw math without referencing existing paradigms, would take a junior developer months, if not years. Therefore, we leveraged established theories and adaptations, such as the Turk algorithm (popularized by a fellow 42 student), alongside mathematical concepts to understand and implement Radix and chunk-based Insertion sorts.

Finally, working as a duo was an incredible opportunity. Throughout the entire project, we coded, debugged, and learned side by side. We maintained a very clean organizational structure: we researched project architecture models, strictly applied Conventional Commits, and managed our workflow using a Kanban board. Interestingly, despite exchanging many text messages, our communication functioned best through our Trello cards and detailed commit messages rather than casual chat. This async, documentation-first approach is an excellent indicator of professional performance and teamwork.

*Feel free to explore our entire workflow, daily logs, and documentation on our [Trello Board](https://trello.com/b/hEQeEnAV).*

## Instructions

### Build

A Makefile is provided to compile the source files to the required output using cc with the flags `-Wall`, `-Wextra`, and `-Werror`.

```bash
make
```
### Usage
Run the program with a list of integers as arguments. The first argument will be at the top of stack

```bash
./push_swap 2 1 3 6 5 8
```

#### Strategy Selectors:

 

**Strategy Selectors:**
You can force the program to use a specific algorithmic complexity by passing an optional flag as the first argument:
*   `--simple`: Forces the O(n^2) algorithm.
*   `--medium`: Forces the O(n√n) algorithm.
*   `--complex`: Forces the O(n log n) algorithm.
*   `--adaptive`: Selects the strategy based on the calculated disorder (Default behavior).

**Benchmark Mode:**
To see performance metrics (sent to `stderr`), use the `--bench` flag:
```bash
./push_swap --bench --adaptive 4 67 3 87 23
```

## Algorithm & Justification

To enforce a rigorous understanding of algorithmic complexity, this project integrates four distinct sorting strategies.

*   **Simple Strategy O(n^2):**
    *   **Algorithm:** Turk Sort adaptation.
    *   **Justification:** For very small or low-disorder stacks, this baseline algorithm calculates the cheapest movement cost for every node. While technically O(n^2) due to the nested loops checking optimal insertion points, it is extremely efficient in generating the absolute minimum number of operations for tiny datasets.

*   **Medium Strategy O(n√n):**
    *   **Algorithm:** Chunk Sort (Block-based partitioning) combined with the Turk Sort cost-engine.
    *   **Justification:** The stack `a` is mathematically sliced into chunks (approximately √n). We iterate through `a`, pushing elements to `b` if their rank falls within the current chunk limit. This creates a roughly layered stack `b`. Returning the nodes to `a` utilizes the Turk logic to find the absolute cheapest moves. This bounds the operations to the O(n√n) complexity class while maximizing efficiency.

*   **Complex Strategy O(n log n):**
    *   **Algorithm:** Radix Sort (LSD) adaptation using mapped ranks.
    *   **Justification:** Instead of sorting raw integer values (which could require up to 32 bits), we first map the array to discrete ranks (0 to N-1). The algorithm evaluates the binary representation of these ranks bit by bit. Zeros are pushed to stack `b`, ones are rotated in stack `a`. Because the outer loop runs log_2(N) times (the bit-length of the maximum rank) and the inner loop processes N elements, the time complexity is strictly O(n log n).

*   **Adaptive Strategy:**
    *   **Justification:** Before any moves are made, a disorder metric (between 0 and 1) is calculated by counting out-of-order pairs. 
        *   Disorder < 0.2: Triggers the Simple algorithm.
        *   0.2 <= Disorder < 0.5: Triggers the Medium algorithm.
        *   Disorder >= 0.5: Triggers the Complex algorithm.



## Resources

### References
*   Big-O Notation and Time Complexity formulas.
*   Donald Knuth's foundational algorithms.
*   Push_swap subject documentation version 1.1.


## Library Overview

To ensure maintainability and readability, the project is structured with a highly modular architecture. Instead of a monolithic codebase, functions are grouped by responsibility.

### The Core Architecture (`push_swap.h`)
This is the main header of the project, orchestrating the flow of data. To make navigation easier, the functions are divided into logical domains:

*   **Parser & Validation (`is_valid`, `has_duplicate`, `parse_arguments`):** The frontline defense of the program. It ensures data integrity by preventing duplicates, validating integer limits, and identifying user flags before any memory is allocated.
*   **Stack Management (`init_push_swap`, `free_stack`, `get_rank`):** Responsible for the lifecycle of the data structure, ensuring safe memory allocation and strict leak prevention (`free_stack`) during cleanup.
*   **The Instruction Set (`pa`, `ra`, `sa`, `rrr`, etc.):** Clean, isolated implementations of the mandatory physical movements allowed by the project rules.
*   **Metrics & Benchmarking (`compute_disorder`, `benchmark`):** Advanced diagnostic tools that analyze the stack's initial state to feed the Adaptive strategy, dynamically choosing the best algorithm based on mathematical disorder.
*   **Controllers (`simple_sort`, `medium_sort`, `complex_sort`):** The execution entry points that trigger the respective algorithmic strategies.

### Algorithmic Modules
To separate the mathematical logic from the structural logic, the sorting algorithms are contained within their own domains:

*   `src/algorithms/common/common.h`: The heart of the cost-engine (Turk Sort algorithm). It calculates the "cheapest" move possible. By isolating this engine in a `common` module, it can be shared and reused by both the Simple and Medium strategies, proving strong code reusability.
*   `src/algorithms/simple/` & `src/algorithms/medium/`: Hold the specific logic for $O(n^2)$ and $O(n\sqrt{n})$ partitioning, feeding their data into the `common` cost-engine.
*   `src/algorithms/complex/complex.h`: Houses the Radix Sort strategy. Because Radix relies on binary bitwise operations rather than individual move-cost calculations, it is intentionally decoupled from the Turk engine. It runs independently, mathematically optimized to respect the strict movement limits of the curriculum.

### Auxiliary Functions (`libft`)
This project utilizes a customized, streamlined version of my personal C library, `libft`. To maintain a lightweight footprint, only the essential string manipulation and memory functions required for `push_swap` were included. 

The complete, standard version of my library can be explored here: [devadrianoabner/lib_ft](https://github.com/devadrianoabner/lib_ft).

## Project Structure

The codebase is strictly organized by domain. This modularity ensures that the parsing logic, the mathematical metrics, and the sorting algorithms are completely independent of each other.

```text
.
├── Makefile                # Compilation rules and execution targets
├── include/
│   └── push_swap.h         # Core header file centralizing all prototypes and structures
├── lib_ft/                 # Customized, lightweight C library for memory and strings
└── src/
    ├── main.c              # Program entry point
    ├── algorithms/         # The core sorting logic
    │   ├── common/         # Cost-engine (Turk Sort) shared between Simple and Medium
    │   ├── complex/        # Radix Sort implementation O(n log n)
    │   ├── medium/         # Chunk Sort implementation O(n√n)
    │   └── simple/         # Baseline Turk Sort for tiny stacks O(n²)
    ├── error/              # Error handling and safe exits
    ├── init/               # Data structure initialization
    ├── metrics/            # Diagnostics: counts operations, benchmarks, and calculates disorder
    ├── operations/         # The allowed physical moves (pa, pb, ra, rra, sa, etc.)
    ├── parse/              # Input validation, flag detection, and duplicate checks
    ├── stack/              # Linked list management (building, inspecting, and freeing)
    └── strategy/           # The Dispatcher: selects the algorithm based on the stack's disorder
```

### Git Workflow & Branching Strategy

Because this project was developed collaboratively, we adopted a strict feature-branch workflow inspired by Git Flow. This prevented merge conflicts and ensured that every algorithm and feature was thoroughly tested in isolation before reaching production. 

Our repository history reflects this professional methodology through structured branch naming conventions:

*   **`feat/*` (Feature Branches):** Used to develop isolated functionalities. 
    *   *Examples:* `feat/parser-validation`, `feat/strategy-dispatch`, `feat/disorder-metric`, `feat/medium`, `feat/complex`.
*   **`refactor/*` (Refactoring Branches):** Used when restructuring existing code without altering external behavior, ensuring the codebase remained clean as the complexity grew.
    *   *Example:* `refactor/parser-flags`.
*   **`fix/*` (Bugfix Branches):** Dedicated to resolving specific bugs or formatting issues without disrupting the main development flow.
    *   *Examples:* `fix/removed-tail-dependencies` (pointer safety), `fix/norminette` (compliance with the 42 coding standard).

## Technical Choices

*   **Rank Normalization:** To prevent overflow issues and standardize the Radix sort, all input integers are indexed and replaced by their sequential rank before the actual sorting begins.
*   **Modular Architecture:** The project is heavily decoupled. Parsing, algorithms, and stack operations (`sa`, `pb`, `rra`, etc.) live in strict, isolated directories. The cost-engine was built as a `common` library so it could be modularly shared between different complexity strategies.
*   **Memory Management:** All heap-allocated memory is properly freed when necessary, with zero tolerance for leaks. In case of errors (e.g., duplicates, non-integers), the program safely frees resources and outputs "Error" to standard error.

### AI usage & The Paradigm Shift in Learning

As encouraged by the curriculum for reducing tedious tasks and exploring technical explanations, AI was used throughout this project as a pair-programming partner. However, its role extended far beyond algorithm structuring:

*   **Understanding Bitwise Logic:** AI helped demystify how to extract specific bits using shifts (`>>`) and masks (`&`) to construct the Radix Sort condition without providing raw code.

*   **Mathematical Structuring:** For the O(n√n) chunk limit calculation, AI assisted in brainstorming a brute-force integer square-root `while` loop, allowing us to bypass the external `<math.h>` library.

*   **Architecture & Pointer Debugging:** Used as a sounding board to trace logic flaws, specifically catching a critical pointer trap where `stack_a` head references could be lost during consecutive `pb` operations inside while-loops.

*   **Architecture & Pointer Debugging:** Used as a sounding board to trace logic flaws, specifically catching a critical pointer trap where `stack_a` head references could be lost during consecutive `pb` operations.

*   **Mathematical Structuring:** For the O(n√n) chunk limit calculation, AI assisted in brainstorming a brute-force integer square-root `while` loop, allowing us to bypass the external `<math.h>` library.

*   **Continuous Code Review:** When I started studying high-level programming in 2021(`adrianda`), a thorough code review could take days to complete. Today, it takes hours and a few thousand tokens. This AI-assisted review is a continuous evolution of the workflow I’ve applied to my previous 42 projects, such as [ft_printf](https://github.com/devadrianoabner/ft_printf) and [Get Next Line (GNL)](https://github.com/devadrianoabner/get_next_line). However, this speed requires strict discipline to ensure my "debugging eye" remains sharp and independent.

*   **Information Consumption & Conceptual Debate:** The traditional routine of passively watching tutorials or scrolling through `man` pages has evolved. Now, I frequently use AI as an interactive intermediary. Even when consulting primary sources, I feed the articles or documentation into the AI to debate the concepts, test edge cases, and solidify my understanding. Documenting this process has drastically improved my knowledge absorption and project creation methodology.

Following the 42 guidelines, AI has become an undeniable pillar of modern production—a tool that drastically reduces development time when used correctly. 

This shift leaves us with a defining reflection for our generation of software engineers: *Are AI tools forging developers with unprecedented agility, or are they silently eroding our foundational problem-solving grit?* The answer, ultimately, lies not in the AI itself, but in the consciousness and discipline of the developer wielding it.