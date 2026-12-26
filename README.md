# SUPERMARKET-BILLING-SYSTEM
# Supermarket Billing System using Structures and Files

**Course:** 26GE005 – Problem Solving Using C

## Project description
A C mini project for managing supermarket products and generating customer bills using structures and file handling.

## Features
- Add products with ID, name, price and stock quantity
- Display all products
- Search products by ID
- Generate bills and calculate the grand total
- Check stock and update quantity after purchase
- Save bill details in `bills.txt`

## C concepts used
Structures, functions, arrays, strings, loops, decision-making and file handling (`fopen`, `fread`, `fwrite`, `fseek`, `fclose`).

## Compile and run
With GCC:
```bash
gcc supermarket.c -o supermarket
./supermarket
```
On Windows:
```bash
gcc supermarket.c -o supermarket.exe
supermarket.exe
```

The program creates `products.dat` for product records and `bills.txt` for bill records in the program's working folder. Product names are entered as one word in this basic version.
