# Lab 3: Algorithms, Pointers, File Validation and C++

Four short programs, one per task.

| File | What it does |
|---|---|
| `odd_even.c` | Moves odd numbers ahead of even numbers in a single pass, iteratively and recursively |
| `currency_exchange.c` | Converts USD to AED with a $300 cap, returning two results through pointers |
| `file_validator.c` | Reads `students.txt`, skips corrupted records and averages the valid marks |
| `energy_controller.cpp` | C++ templates, default arguments, pass by pointer and reference, formatted output |

`students.txt` is the input for `file_validator.c`.

## Build and run

Run these from inside this folder:

```
gcc odd_even.c -o odd_even
gcc currency_exchange.c -o currency_exchange
gcc file_validator.c -o file_validator
g++ energy_controller.cpp -o energy_controller
```

Then run each one, for example `./file_validator`.

## Example output

`currency_exchange` with an input of 450:

```
Amount provided   : $450.00 USD
Amount converted  : 1101.00 AED
Leftover returned : $150.00 USD
```

`file_validator` with the included `students.txt`:

```
Valid records     : 4
Corrupted records : 3
Average mark      : 89.50
```
