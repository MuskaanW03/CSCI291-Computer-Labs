# Lab 2: Smart Warehouse and Cargo Logistics Controller

A menu-driven program that manages cargo records and a stream of tracking IDs.

## Objective

Practise array manipulation, 2D grids, structs and case-insensitive string comparison.

## Features

- Register cargo with weights for four zones; a skipped zone is stored as `-1`
- Grade each complete record: HD (85 kg and up), D (75-84), C (65-74), P (50-64), F (below 50)
- Search by cargo ID, supplier or item name, and update the record
- List the heaviest cargo and the full database
- Array tools: reset, delete, insert, flip, find duplicates, reshape and transpose

## Files

- `warehouse_logistics.c`: the whole program

## Build and run

```
gcc -Wall warehouse_logistics.c -o warehouse_logistics
./warehouse_logistics
```

## Example

Registering cargo 101 with zone weights 20, 25, 22 and 21:

```
[SUCCESS] Updated Record: Total Weight = 88 kg, Status = HD
```
