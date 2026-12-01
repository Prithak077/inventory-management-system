# Inventory Management System

A console program for keeping track of items in stock. The same program is written twice, once in **C++** and once in **Java**, with the same menu and the same data file.

## Features

- Add items with a name, quantity and price
- View all items in a table
- Search items by name
- Stock in and stock out (it won't let stock go below zero)
- Change an item's price
- Delete items
- Low-stock report (5 or fewer units)
- Total number of units and total stock value
- Saves everything to `inventory.csv`, so the data is still there next time
- Checks every input and asks again if it isn't valid

## Run the C++ version

You need a C++ compiler such as g++ (MinGW / TDM-GCC on Windows).

```bash
cd cpp
g++ -std=c++11 -o inventory inventory.cpp
./inventory          # on Windows: inventory.exe
```

## Run the Java version

You need a JDK (Java 8 or newer).

```bash
cd java
javac Inventory.java
java Inventory
```

## Sample output

A real session with the C++ version: adding three items, searching, a stock-in, a stock-out and the reports. The menu is shown once here to keep it short.

```text
===== Inventory Management System =====
1) Add item
2) View all items
3) Search by name
4) Stock in / stock out
5) Change price
6) Delete item
7) Low-stock report
8) Total stock value
0) Exit
Choose an option: 1

Item name: Rice 25kg
Quantity: 12
Price per unit: 2450
Added "Rice 25kg" with ID 1.

Choose an option: 2

ID   Name                         Qty       Price
-------------------------------------------------
1    Rice 25kg                     12     2450.00
2    Cooking Oil 1L                 4      310.50
3    Sugar 1kg                     30       95.00

Choose an option: 3

Search for: oil
ID   Name                         Qty       Price
-------------------------------------------------
2    Cooking Oil 1L                 4      310.50

Choose an option: 4

Item ID: 2
Current quantity of Cooking Oil 1L: 4
1) Stock in   2) Stock out
Choose: 1
How many? 10
New quantity: 14

Choose an option: 4

Item ID: 1
Current quantity of Rice 25kg: 12
1) Stock in   2) Stock out
Choose: 2
How many? 9
New quantity: 3

Choose an option: 7

Items with 5 or fewer in stock:
ID   Name                         Qty       Price
-------------------------------------------------
1    Rice 25kg                      3     2450.00

Choose an option: 8

3 items, 47 units in stock.
Total stock value: 14547.00

Choose an option: 0

Saved. Goodbye!
```

The data file after that session (`inventory.csv`):

```text
1,Rice 25kg,3,2450.00
2,Cooking Oil 1L,14,310.50
3,Sugar 1kg,30,95.00
```

## How it works

- Each item is a record with an ID, name, quantity and price (`struct Item` in C++, `class Item` in Java).
- All items are kept in a list (`std::vector` in C++, `ArrayList` in Java).
- IDs are given out in order and never reused, even after a delete.
- The list is written to `inventory.csv` after every change and read back when the program starts.

## Project structure

```text
inventory-management-system/
├── cpp/
│   └── inventory.cpp
├── java/
│   └── Inventory.java
└── README.md
```

## Author

Prithak Luitel · [LinkedIn](https://www.linkedin.com/in/prithakluitel/)
