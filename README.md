# Data-Structures-and-Algorthims-Project

A console-based social network application written in C++ that models users and friend relationships using hash-based graph structures (`std::unordered_map` and `std::unordered_set`).

## Setup
Initialize the `rapidcsv` submodule before building:
```bash
git submodule update --init --recursive
```

## To Run Project
Build the project with `make`, then run the executable:
```bash
make
./build/DSA_Proj
```

* **Demo Mode** (initializes the graph with starter values):
  ```bash
  ./build/DSA_Proj -D
  ```

## CSV File Format
CSV files used to load users or run Automatic CSV Mode should use a header row and pipe-separated (`|`) attributes:
```csv
id,attributes
10,cpp|graphs
20,algorithms|testing
30,embedded|firmware
```
*Rows with `id = 0` are skipped automatically.*