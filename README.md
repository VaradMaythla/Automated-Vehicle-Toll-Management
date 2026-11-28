# Automated Vehicle Toll Management System

**PPS Project 11 — C Programming**

## 1. Project overview
A console-based C application that records vehicles entering a highway toll plaza, calculates toll charges, stores transactions, searches records, and generates daily collection reports.

## 2. Features
- Vehicle registration: Car, Truck, Bus and Bike
- Toll calculation based on vehicle type
- 20% sample off-peak discount from 10:00 PM to 6:00 AM
- Transaction storage using a structure and a dynamically allocated array
- Dynamic memory expansion with `realloc()`
- Search by vehicle number or date
- Daily report with vehicle counts and total collection
- CSV file storage and automatic loading on the next run
- Memory release using `free()` before exit

## 3. Sample toll rates
These are demonstration rates because the project brief does not provide fixed rates.

| Vehicle | Base toll |
|---|---:|
| Car | Rs. 100 |
| Truck | Rs. 250 |
| Bus | Rs. 200 |
| Bike | Rs. 50 |

Off-peak discount: 20% for entries from 22:00 through 05:59.

You can change the rates in `getBaseToll()` in `main.c`.

## 4. Requirements
- GCC compiler
- VS Code (optional)
- Windows, Linux or macOS terminal

## 5. Compile and run

### Windows (MinGW GCC)
Open a terminal in this project folder:

```bash
gcc main.c -o toll_management
toll_management.exe
```

### Linux / macOS
```bash
gcc main.c -o toll_management
./toll_management
```

## 6. How to use
1. Run the program.
2. Choose `1` to register a vehicle.
3. Enter the vehicle number, type, date (`DD-MM-YYYY`) and time (`HH:MM`).
4. The program displays the base toll, discount and final toll.
5. Choose `2` to view all transactions.
6. Choose `3` to search by vehicle number or date.
7. Choose `4` to generate a daily report.
8. Choose `5` to save manually, or `0` to save and exit.

Transactions are stored in `toll_transactions.csv` in the current working directory. Keep this file with the program if you want to retain your records.

## 7. Algorithm
1. Start the program.
2. Load saved transactions from the CSV file.
3. Display the menu.
4. Read the user's choice.
5. If vehicle registration is selected:
   - Read vehicle number, type, date and entry time.
   - Find the base toll using the vehicle type.
   - Apply the off-peak discount when applicable.
   - Add the transaction to the dynamic array.
   - Save the updated records.
6. If viewing or searching is selected, display matching records.
7. If daily report is selected, count each vehicle type and calculate total collection for the selected date.
8. Repeat until the user selects Exit.
9. Save records, free allocated memory and stop.

## 8. C concepts used
- Input/output: `printf()`, `fgets()`
- Decision making: `if`, `switch`
- Loops: `for`, `while`, `do-while`
- Functions for modular programming
- Structures and arrays
- Pointers
- Dynamic memory: `malloc()` through `realloc()` and `free()`
- File handling: `fopen()`, `fgets()`, `fprintf()`, `fclose()`

## 9. Limitations / possible improvements
- The date check validates the format and basic ranges, not the number of days in each month.
- The program is designed for a single local toll-plaza computer, not multiple connected booths.
- The sample toll rates and discount can be replaced with rates provided by the instructor.
- A future version could add administrator login, multiple toll plazas and stronger input validation.

## 10. Author
**Name:** Add your name  
**Course:** B.Tech CSE (AI & ML)  
**Subject:** Programming for Problem Solving
