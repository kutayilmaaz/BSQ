# BSQ — Biggest Square

BSQ is a 42 İstanbul Piscine project written in C. It finds the largest square that fits in a rectangular map and contains no obstacles, then prints the map with that square filled in. If several squares have the same size, it picks the topmost one, then the leftmost.

## Build and run

Build with `make` and a C compiler available as `cc`.

```sh
make
./bsq map.txt
./bsq map1.txt map2.txt
./bsq < map.txt
```

With no file arguments, `bsq` reads from standard input. With multiple files, it processes them in order and separates results with a blank line. Invalid maps and unreadable files produce `map error`.

## Map format

The first line contains the number of rows followed immediately by three distinct printable characters for empty cells, obstacles, and the filled square, in that order. Each row must have the same nonzero width, contain only empty or obstacle characters, and end with a newline. The header also ends with a newline.

For example, save the following as `map.txt`. The header declares four rows, `.` for empty cells, `o` for obstacles, and `x` for the filled square.

```text
4.ox
.....
....o
.....
o....
```

`./bsq map.txt` prints this result.

```text
xxx..
xxx.o
xxx..
o....
```

## Algorithm

The solver scans the map from top to bottom and left to right. At each empty cell, it computes the largest square ending at that cell as one plus the minimum of the values above, to the left, and diagonally above-left. Obstacles have value zero. An empty cell in the first row or column has value one.

The search takes `O(rows × columns)` time and uses `O(columns)` extra space for two rows of dynamic programming values. The program also keeps the input map in memory.

## Tests

Run `make` and then `sh tests/run.sh`. GitHub Actions runs both commands on pushes to `main` and on pull requests.

## Authors

- [Kutay Yılmaz (@kutayilmaaz)](https://github.com/kutayilmaaz)
- [Ceyda (@ceydatigerr)](https://github.com/ceydatigerr)
