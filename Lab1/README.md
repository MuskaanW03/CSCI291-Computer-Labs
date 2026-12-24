# Lab 1: Automated Car Wash and Detailing Bay Controller

A self-service car wash kiosk that runs in the terminal.

## Objective

Build a menu-driven program from single-purpose functions, tracking supplies, prices and revenue without arrays, pointers or structs.

## Features

- **Customer mode:** three wash packages, availability based on remaining water, soap and wax, coin payment (1.00, 0.50, 0.25 AED), change and low-supply warnings
- **Admin mode** (passcode `1357`, set by the lab specification): view inventory and sales, replenish supplies, change prices, reset revenue

## Files

- `carwash_sim.c`: the whole program

## Build and run

```
gcc -Wall carwash_sim.c -o carwash_sim
./carwash_sim
```

On Windows, run `carwash_sim.exe`.

## Example

After one Basic Eco Wash, the admin inventory screen shows:

```
Water Level   : 130.0 L
Soap Level    : 700.0 mL
Wax Level     : 400.0 mL
Total Revenue : AED 15.00
```
