*This project has been created as part of the 42 curriculum by aakpinar.*

# push_swap

## Description

`push_swap` sorts a list of integers with two stacks, `a` and `b`, and a
limited set of instructions. The numbers are given as arguments (the first
one is the top of stack `a`); the program prints the instructions that sort
them in ascending order, one per line, using as few instructions as possible.

| Instruction | Effect |
|---|---|
| `sa` / `sb` / `ss` | swap the first two elements of `a` / `b` / both |
| `pa` / `pb` | move the top of `b` to `a` / the top of `a` to `b` |
| `ra` / `rb` / `rr` | rotate `a` / `b` / both: the first element becomes the last |
| `rra` / `rrb` / `rrr` | reverse rotate `a` / `b` / both: the last element becomes the first |

The bonus program, `checker`, reads instructions from the standard input,
runs them on the given stack and prints `OK` if `a` ends up sorted and `b`
empty, `KO` otherwise.

Both programs print `Error` on the standard error for a non-integer argument,
a value outside the `int` range or a duplicate (and `checker` also for an
unknown or badly formatted instruction). Without arguments they print nothing.

## Instructions

Build:

```sh
make          # push_swap
make bonus    # checker
make clean    # remove object files
make fclean   # remove object files and programs
make re       # rebuild push_swap
```

Run:

```sh
./push_swap 2 1 3 6 5 8
./push_swap "3 2 1"                                     # one argument works too
ARG="4 67 3 87 23"; ./push_swap $ARG | wc -l            # number of instructions
ARG="4 67 3 87 23"; ./push_swap $ARG | ./checker $ARG   # OK
```

`checker` can also be used by hand: type one instruction per line, then
press `Ctrl+D`.

## Algorithm

1. Every value is replaced by its rank (0 for the smallest, n - 1 for the
   biggest), so the sort only works with the numbers 0 to n - 1.
2. **Up to 5 numbers:** the smallest values are pushed to `b` until 3 are
   left in `a`; those 3 are sorted in at most 2 instructions, then `b` is
   pushed back. 3 numbers need at most 2 instructions, 5 numbers at most 10.
3. **More than 5 numbers (chunk sort):**
   - Phase 1: values are pushed to `b` window by window. The window holds
     the ranks up to `b size + n / 25 + 10`, so it moves up as `b` fills.
     The smaller values of the window go to the bottom of `b` (`rb`, or `rr`
     when `a` has to rotate anyway). If only the bottom of `a` is inside the
     window, `rra` brings it up.
   - Phase 2: the biggest value left in `b` is brought to the top with the
     shorter rotation and pushed back to `a`, until `b` is empty.

On random inputs this takes about 560 instructions for 100 numbers (limit 700)
and about 4900 for 500 numbers (limit 5500).

## Resources

- [Sorting algorithm](https://en.wikipedia.org/wiki/Sorting_algorithm)
- [Stack (abstract data type)](https://en.wikipedia.org/wiki/Stack_(abstract_data_type))
- [Big O notation](https://en.wikipedia.org/wiki/Big_O_notation)
- [Time complexity](https://en.wikipedia.org/wiki/Time_complexity)
- [push_swap_visualizer](https://github.com/o-reo/push_swap_visualizer):
  shows each instruction step by step

### AI usage

- I used AI for support while writing this README.
- For the bonus part, I researched with AI the topics I needed to learn in
  depth, down to their finest details and the theory behind them.
- I got help from AI to test the project.
