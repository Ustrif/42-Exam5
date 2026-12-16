# Exam 05 by raydogmu

This repository contains two small C projects: **BSQ** and **Life**.

## Projects

### BSQ

BSQ reads one or more maps and finds the largest square that contains no
obstacles. It fills the selected square with the map's fill character and
prints the resulting map. Maps can be passed as command-line arguments, or
provided through standard input when no file arguments are given.

### Life

Life simulates Conway's Game of Life on a finite board. The program reads
movement and drawing commands from standard input to create the initial board,
runs the requested number of iterations, and prints the final state.

## Building and running

Each project has its own Makefile. Run the commands from the corresponding
project directory:

```sh
cd BSQ
make          # Compile and run the bundled map examples
make re       # Recompile the bsq executable
make debug    # Compile and run with Valgrind
make fclean   # Remove the bsq executable
```

```sh
cd Life
make          # Compile and run the bundled example
make debug    # Compile and run the input example with Valgrind
make fclean   # Remove the a.out executable
```

For example, after building BSQ, run it with a map file:

```sh
./bsq maps/map1
```

Life takes the board width, height, and iteration count as arguments; its
initial drawing commands are read from standard input:

```sh
echo 'sdxddssaaww' | ./a.out 5 5 0
```

## My Notes

The exam I took had BSQ and contained 10 tests. `map1`, `map2`, and `map3` were
definitely included, and the final map was a huge one, similar to `map8`. I
don't think the exam tested any error cases. I believe I passed with this
project.

## BSQ map representation

BSQ stores the map in a dynamically allocated, one-dimensional `int *` array.
For a cell at row `r` and column `c`, its index is `r * width + c`. An obstacle
is stored as `0`, while an empty cell starts as `1`.

The algorithm then reuses the same array for dynamic programming. For each
non-edge empty cell, it stores `1 + min(left, up, upper-left)`, which represents
the largest obstacle-free square ending at that cell. After finding the
largest square, the program marks its cells as `-1` and prints those cells
using the fill character.
