# Matrix Calculator with Complex Numbers

Programming project, Faculty of Engineering, Ain Shams University, Computers and Communications Department. Team of five members.

A single-file C++ program that reads a matrix of real or complex numbers, applies one operator, and prints the result. Supported operators: `+`, `-`, `*`, `/`, `^`, `T` (transpose), `D` (determinant), `I` (inverse). Any invalid input prints `ERROR`.

## Build and run

```
g++ -std=c++17 -O2 main.cpp -o matrix
./matrix
```

The program reads the first matrix on one line, then the operator on the next line, then the second matrix (for `+ - * /`) or the exponent (for `^`) on a third line.

Example:

```
[1 2;3 4]
*
[5 6;7 8]
```

## Files

| File | Contents |
| --- | --- |
| `main.cpp` | the whole program: five blocks, one per member |
| `docs/design_diagram.pdf` | the design diagram |
| `docs/task_distribution.pdf` | who wrote which functions, and the assumptions the team settled |

## Team

| # | Student | Student ID | Block |
| --- | --- | --- | --- |
| 1 | Omar Mohamed Mostafa | 2500469 | input and validation |
| 2 | Awsam Gamal | 2500137 | basic operations |
| 3 | Eyad Alaa Ibrahim | 2500073 | determinant and inverse |
| 4 | Hamza Mohamed Mahmoud Shoukry | 2500330 | power and output |
| 5 | Omar Mohamed Elsaeed | 2500715 | the main program |
