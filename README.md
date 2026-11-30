*This project has been created as part of the 42 curriculum by antmacha, leode-fr.*

# push_swap

## Description

`push_swap` sorts a list of integers using two stacks (`a` and `b`) and a limited
set of operations (`sa`, `sb`, `ss`, `pa`, `pb`, `ra`, `rb`, `rr`, `rra`, `rrb`, `rrr`).
The program does not print the sorted numbers: it prints the **sequence of
operations** that sorts stack `a` in ascending order (smallest on top), using as
few operations as possible.

The goal of the project is to make algorithmic complexity concrete. The binary
embeds four strategies:

| Strategy | Flag | Algorithm | Complexity (in operations) |
|---|---|---|---|
| Simple | `--simple` | Minimum extraction | O(n²) |
| Medium | `--medium` | Chunk-based sort (√n chunks) | O(n√n) |
| Complex | `--complex` | LSD binary radix sort | O(n log n) |
| Adaptive | `--adaptive` (default) | Picks one of the above from the measured disorder | depends on regime |

An optional `--bench` mode prints statistics on `stderr`.

## Instructions

### Compilation

```bash
make        # builds ./push_swap
make clean  # removes object files
make fclean # removes object files and the binary
make re     # full rebuild
```

The project is compiled with `cc -Wall -Wextra -Werror`.

### Usage

```bash
./push_swap [--simple | --medium | --complex | --adaptive] [--bench] <numbers...>
```

- Numbers can be given as separate arguments or in one quoted string:
  `./push_swap 3 2 1` and `./push_swap "3 2 1"` are equivalent.
- The first number is the top of stack `a`.
- Without a strategy flag, `--adaptive` is used.
- Without any argument, the program prints nothing.
- On invalid input (non-integer, out of `int` range, duplicates), the program
  prints `Error` on `stderr` and exits with status 1.

### Examples

```bash
$ ./push_swap 2 1 3 6 5 8 | wc -l
16
$ ARG="4 67 3 87 23"; ./push_swap --complex $ARG | ./checker_linux $ARG
OK
$ ./push_swap --bench --adaptive $ARG 2> bench.txt | ./checker_linux $ARG
OK
$ cat bench.txt
[bench] disorder: 40.00%
[bench] strategy: Adaptive / O(n*sqrt(n))
[bench] total_ops: 13
[bench] sa: 0 sb: 0 ss: 0 pa: 5 pb: 5
[bench] ra: 2 rb: 1 rr: 0 rra: 0 rrb: 0 rrr: 0
```

## Algorithms

All complexities below are measured in **number of push_swap operations
generated**, as required by the subject (not in CPU time).

### Disorder metric

Before any move, the program computes the disorder of stack `a`: for every pair
`(i, j)` with `i < j`, the pair is a *mistake* if `a[i] > a[j]`.

```
disorder = mistakes / total_pairs
```

`0` means already sorted, `1` means sorted in reverse order. With fewer than two
elements there is no pair and the disorder is `0`.

### Simple: minimum extraction, O(n²)

1. Find the position of the smallest value in `a`.
2. Bring it to the top with `ra` if it is in the upper half, or `rra` if it is in
   the lower half (shortest path).
3. `pb` it to `b`.
4. Repeat until `a` is empty, then `pa` everything back. Since the minimums were
   pushed in increasing order, `a` ends up sorted.

**Time:** each extraction costs at most n/2 rotations plus 1 push, for n
elements: at most n²/2 + 2n operations, so O(n²).
**Space:** only the two stacks, O(n).

### Medium: chunk-based sort, O(n√n)

1. Each value is replaced by its rank (`index`, from `0` to `n-1`).
2. Stack `a` is split into √n chunks of √n consecutive ranks. For the current
   chunk, elements of `a` whose rank belongs to it (or to a previous chunk) are
   pushed to `b` with `pb`; the others are rotated with `ra`. When the chunk is
   full, the limit moves to the next chunk.
3. Once `a` is empty, the largest rank of `b` is brought to the top (`rb` or
   `rrb`, shortest path) and pushed back with `pa`, until `b` is empty.

**Time:**
- Push phase: there are √n chunks, and each chunk needs at most one full turn of
  `a` (≤ n rotations), so at most n√n + n operations.
- Push-back phase: chunks are stacked in `b`, the most recent (highest ranks) on
  top. The current maximum is always inside the top chunk, so it is at most √n
  rotations away: at most n√n + n operations.
- Total: O(n√n).

**Space:** the two stacks plus one `index` field per node, O(n).

### Complex: LSD binary radix sort, O(n log n)

1. Each value is replaced by its rank (`0` to `n-1`), so that only non-negative
   numbers with at most ⌈log₂ n⌉ bits remain.
2. For each bit, from the least significant to the most significant: go through
   all n elements of `a`; if the bit is `0`, `pb`, otherwise `ra`. Then `pa`
   everything back.
3. After the last bit, `a` is sorted (radix sort is stable at each pass).

**Time:** each pass costs n operations (one `pb` or `ra` per element) plus at
most n `pa`. There are ⌈log₂ n⌉ passes, so at most 2n⌈log₂ n⌉ operations:
O(n log n). For 500 numbers, this is always 6784 operations.
**Space:** the two stacks plus one `index` field per node, O(n).

### Adaptive (default)

The adaptive strategy measures the disorder, then chooses:

| Disorder | Method used | Complexity |
|---|---|---|
| `< 0.2` | Simple (minimum extraction) | O(n²) |
| `0.2 ≤ d < 0.5` | Medium (chunk sort) | O(n√n) |
| `≥ 0.5` | Complex (radix sort) | O(n log n) |

If the stack is already sorted, nothing is printed.

**Rationale for the thresholds:**
- **Low disorder (< 0.2):** the list is almost sorted, so the minimum is usually
  at or near the top of `a`. Minimum extraction then needs very few rotations
  and gets close to 2n operations in practice. Its worst case stays O(n²), as
  required for this regime.
- **Medium disorder (0.2 to 0.5):** values are partly grouped, so the chunk sort
  finds the elements of each chunk quickly. On 100 numbers it is also cheaper
  than the radix sort (about 800 operations against 1084).
- **High disorder (≥ 0.5):** the order of the input gives no useful information.
  The radix sort has a fixed cost of O(n log n) whatever the order, and it is the
  best of our three methods on large random inputs.

The thresholds `0.2` and `0.5` are those of the subject, and each regime uses
the method whose upper bound matches the required complexity class.

**Space:** O(n) in every regime (the two stacks and the rank of each node).

### Benchmark mode

With `--bench`, after sorting, the program prints on `stderr`:
- the disorder as a percentage with two decimals,
- the strategy name and its complexity class,
- the total number of operations,
- the count of each operation type.

The operations themselves stay on `stdout`, so the output can still be piped to
the checker.

### Measured performance

Default mode (`--adaptive`), 100 random inputs per size:

| Size | Min | Average | Max |
|---|---|---|---|
| 100 numbers | 762 | 950 | 1084 |
| 500 numbers | 6784 | 7407 | 8243 |

## Contributions

- **leode-fr:** argument parsing, simple algorithm (minimum extraction), medium algorithm (chunk
  sort), adjustments of the benchmark mode.
- **antmacha:** argument parsing and error handling, stack operations, complex
  algorithm (radix sort), disorder metric and adaptive selection, benchmark mode,
  memory management.

## Resources

- [Binary radix sort, step by step (Claude artifact)](https://claude.ai/artifact/GXwX9TtLFZPRUv6jb7sBMs):
  an interactive walkthrough of the binary radix sort used by the complex
  strategy.
- [Chunk sort (YouTube)](https://www.youtube.com/watch?v=KMLnRxG0Nc0):
  video explaining the chunk-based sort used by the medium strategy.
- [Selection sort (Wikipedia)](https://en.wikipedia.org/wiki/Selection_sort):
  the minimum extraction used by the simple strategy is an adaptation of
  selection sort.

### Use of AI

AI (Claude) was used as a review and testing assistant, not to write the
algorithms:
- **Code review:** reviewing the disorder function (it found a loop that ignored
  the last element) and the norm errors.
- **Small refactoring:** replacing `printf` with `write` (helper `ft_putnbr`).
- **Testing:** writing throwaway test scripts (a checker, random inputs, edge
  cases, simulated `malloc` failures to check for leaks and crashes).
- **Documentation:** drafting this README.

Every suggestion was read, understood and tested by us before being kept.
