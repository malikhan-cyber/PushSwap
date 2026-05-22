*This project has been created as part of the 42 curriculum by alkhan, kmurray.*

# push_swap

## Description

push_swap is a sorting algorithm project from the 42/Codam curriculum. The goal is to sort a list of integers using two stacks (a and b) and a limited set of stack operations, using the fewest operations possible.

The program outputs a sequence of operations that, when applied to stack a, results in stack a being sorted in ascending order with stack b empty.

Available operations: `sa`, `sb`, `ss`, `pa`, `pb`, `ra`, `rb`, `rr`, `rra`, `rrb`, `rrr`

## Instructions

### Compilation

```bash
make          # compiles push_swap
make bonus    # compiles the checker program
make clean    # removes object files
make fclean   # removes object files and binaries
make re       # fclean + all
```

### Usage

```bash
./push_swap [--simple | --medium | --complex | --adaptive] <integers>
```

If no strategy flag is given, `--adaptive` is used by default.

```bash
# Example
./push_swap 4 67 3 87 23

# Force a specific strategy
./push_swap --simple 5 4 3 2 1
./push_swap --complex 4 67 3 87 23

# Count the number of operations
ARG="4 67 3 87 23"; ./push_swap --adaptive $ARG | wc -l

# Benchmark mode (outputs metrics to stderr)
./push_swap --bench 4 67 3 87 23
```

### Checker (bonus)

The checker verifies whether a sequence of operations correctly sorts the stack.

```bash
# Pipe push_swap output into checker
ARG="4 67 3 87 23"; ./push_swap $ARG | ./checker $ARG
# Outputs: OK or KO
```

### Error handling

The program prints `Error` to stderr when:
- An argument is not a valid integer
- A value is outside the int range
- Duplicate values are given

---

## Algorithms

The disorder metric is computed before any moves are made. It is a float between 0 and 1 representing how unsorted stack a is, based on the number of inversions (pairs where a larger number appears before a smaller one).

### Strategy selection (adaptive)

| Condition | Strategy used |
|---|---|
| disorder < 0.2 and n ≤ 10 | Simple sort |
| disorder < 0.2 and n > 10 | Insertion sort |
| 0.2 ≤ disorder < 0.5 | Medium sort (chunk-based) |
| disorder ≥ 0.5 | Complex sort (Radix sort) |

### Simple — O(n²)

Used for very small or nearly sorted inputs. Iteratively finds the minimum (or maximum) element and rotates it into position. Simple and predictable, but generates many operations for large inputs if you use selection sort, thats the reason why we also made a insertion sort. 

#### SlowSort
A quicksort-inspired partitioning strategy, was meant to become n log n, but became not efficient at all, but because it was the one we put most work in, we decided to keep it in the project. A pivot is chosen and elements are partitioned from a to b, then insertion-sorted back. The number of pivots scales with input size:

| Input size | Pivots |
|---|---|
| 0–75 | 1 |
| 75–125 | 2 |
| 125–250 | 3 |
| 250–500 | 4 |

Pivots are chosen using equidistant sampling across the sorted index range.

#### Insertion sort — O(n²)

Used when the stack is nearly sorted (low disorder, more than 10 elements). Elements are pushed to b one by one and inserted back into a in sorted order. Efficient when few elements are out of place.

### Medium — O(n√n)

A chunk-based strategy. The value range is divided into √n chunks. Elements belonging to each chunk are pushed to b in order, then pushed back to a. This reduces the number of operations significantly compared to O(n√n̅) for mid-sized inputs.

### Complex — O(n log n)

Radix sort, extrmely optimal for larg list of numbers, de algorithm first puts all the indexes on -1 so it can start to rank numbers. Ones the numbers are put to negative and then ranked on size. From here you will start bit shifting, but we will do this on the ranking not on the numbers itself, because depending on your listsize that will be your largest number and so you will now by looking at your listsize how many bits you will have. You will start from the bit most on the right, if its 0 push to stack b and then back and do that for every bit untill you've done all the bits. 


---

## Contributions


| Kmurray | Stack architecture, operations, medium algorithms, main program logic, argument parsing and checker |

| Alkhan | Complex radix algorithm, insertion sort, selection sort, own adaptation of qiuicksort and  README |

---

## Resources

- [Big-O Cheat Sheet](https://www.bigocheatsheet.com/)
- [Visualizing push_swap](https://github.com/o-reo/push_swap_visualizer) — useful for debugging your operation sequence
- [42 push_swap explainer (Medium)](https://medium.com/@jamierobertdawson/push-swap-the-least-amount-of-moves-with-two-stacks-d1e76a71789a)

### AI usage

Claude (claude.ai) was used during this project for the following purposes:
- Explaining concepts such as Big-O complexity and inversion counting
- Answering questions about C linked list patterns and loop conditions
- Reviewing logic and suggesting where bugs might occur (without generating code directly)
