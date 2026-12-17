# Smart Resource Allocation & Optimization

A C++ project for the **Algorithm Design and Analysis** practical exam.
The project combines sorting, order-statistic selection, dynamic
programming for the 0/1 Knapsack problem, and runtime benchmarking in
one menu-driven application.

------------------------------------------------------------------------

## Table of Contents

-   [Project Overview](#project-overview)
-   [Features](#features)
-   [Project Structure](#project-structure)
-   [Product Data Model](#product-data-model)
-   [Algorithms](#algorithms)
    -   [Merge Sort](#1-merge-sort)
    -   [Randomized QuickSort](#2-randomized-quicksort)
    -   [Selection Algorithms](#3-selection-algorithms)
    -   [0/1 Knapsack](#4-01-knapsack-dynamic-programming)
-   [Benchmarking](#benchmarking)
-   [CSV Dataset Format](#csv-dataset-format)
-   [Requirements](#requirements)
-   [Build and Run](#build-and-run)
-   [How to Use the Program](#how-to-use-the-program)
-   [Complexity Summary](#complexity-summary)
-   [Implementation Notes and
    Limitations](#implementation-notes-and-limitations)
-   [Possible Improvements](#possible-improvements)

------------------------------------------------------------------------

## Project Overview

The application models a resource-allocation scenario involving a
collection of products. Each product has a price, weight, priority, and
expected profit.

The program provides several algorithmic operations over the same
product data:

1.  Sort products by price or expected profit.
2.  Find ranked products without sorting the entire dataset.
3.  Select a subset of products that maximizes expected profit without
    exceeding a given weight capacity.
4.  Measure and compare the execution time of the sorting algorithms on
    datasets of different sizes.

The application is written in **C++** and uses a text-based menu to make
the operations accessible from one executable.

## Features

### Sorting

-   Merge Sort.
-   Randomized QuickSort.
-   Ascending sorting by:
    -   Product price.
    -   Expected profit.

### Selection

-   Find the kth-cheapest product.
-   Find the median-price product.
-   Find the kth-most-profitable product.

The selection operations use a partition-based selection approach, so
they do not need to fully sort the dataset to retrieve one ranked
element.

### Knapsack Optimization

-   Solve the 0/1 Knapsack problem using dynamic programming.
-   Maximize total expected profit subject to a capacity limit.
-   Reconstruct and display the selected products.
-   Report the maximum profit and total selected weight.

### Benchmarking

-   Compare Merge Sort and Randomized QuickSort.
-   Test datasets containing 100, 1,000, 10,000, and 100,000 products.
-   Benchmark sorting by both price and expected profit.
-   Report elapsed time in microseconds.

------------------------------------------------------------------------

## Project Structure

``` text
ALGO-Project/
│
├── main.cpp
├── product.h
├── sorting.h
├── selection.h
├── knapsack.h
├── benchmark.h
├── storage.h
│
├── products100.csv
├── products1000.csv
├── products10000.csv
└── products100000.csv
```

  -----------------------------------------------------------------------
  File                                Responsibility
  ----------------------------------- -----------------------------------
  `main.cpp`                          Main menu, user input, and
                                      integration of all project modules.

  `product.h`                         Defines the `product` structure
                                      and, if included in the
                                      implementation, product generation
                                      utilities.

  `sorting.h`                         Merge Sort and Randomized QuickSort
                                      implementations.

  `selection.h`                       Partition-based selection and
                                      ranked-product operations.

  `knapsack.h`                        Knapsack result structure and
                                      dynamic-programming implementation.

  `benchmark.h`                       Generic function for measuring
                                      algorithm execution time.

  `storage.h`                         Loading product records from CSV
                                      files and any implemented storage
                                      utilities.

  `products*.csv`                     Input datasets used by the
                                      application and benchmark.
  -----------------------------------------------------------------------

> Keep shared comparison functions such as `byPrice` and `byProfit`
> defined in one header only. If both `sorting.h` and `selection.h`
> define them, including both headers in `main.cpp` can cause
> redefinition errors.

## Product Data Model

The project uses a `product` structure with the following fields:

  -----------------------------------------------------------------------
  Field                   Type                    Description
  ----------------------- ----------------------- -----------------------
  `ProductID`             `int`                   Unique identifier for
                                                  the product.

  `Price`                 `int`                   Product price.

  `Weight`                `int`                   Product weight, used by
                                                  Knapsack.

  `Priority`              `int`                   Product priority value.

  `ExpectedProfit`        `int`                   Expected profit, used
                                                  for sorting, selection,
                                                  and optimization.
  -----------------------------------------------------------------------

The same product records are used by all algorithm modules.

------------------------------------------------------------------------

## Algorithms

### 1. Merge Sort

Merge Sort is a divide-and-conquer sorting algorithm.

**How it works:**

1.  Divide the current array segment into two halves.
2.  Recursively sort the left half.
3.  Recursively sort the right half.
4.  Merge the two sorted halves into one sorted segment.

The implementation accepts a comparison function, allowing it to sort
products by different fields without duplicating the algorithm.

**Complexity:**

-   Best case: `O(n log n)`
-   Average case: `O(n log n)`
-   Worst case: `O(n log n)`
-   Auxiliary space: `O(n)`

Merge Sort is stable when equal elements are taken from the left half
before the right half during merging.

### 2. Randomized QuickSort

Randomized QuickSort is another divide-and-conquer sorting algorithm.

**How it works:**

1.  Select a pivot randomly from the current array segment.
2.  Move the pivot to the end of the segment.
3.  Partition the segment so that elements ordered before or equal to
    the pivot are placed on its left, and the remaining elements are
    placed on its right.
4.  Recursively sort the two partitions.

The implementation also accepts a comparison function, so it can sort by
price or expected profit.

**Complexity:**

-   Expected time: `O(n log n)`
-   Worst-case time: `O(n²)`
-   Auxiliary space: typically `O(log n)` expected recursion stack
    space; worst-case recursion depth can be `O(n)`.

Randomization makes consistently poor pivot choices less likely, but it
does not eliminate the theoretical worst case.

### 3. Selection Algorithms

Selection finds an element at a requested rank without fully sorting all
products.

The project exposes three operations:

#### Kth Cheapest Product

Returns the product at position `k` when products are ordered by
ascending price.

For example, `k = 1` returns a product with the minimum price.

#### Median-Price Product

Returns the product at the middle rank under the implementation's median
convention.

For an even number of products, the implementation selects the lower
middle element when using zero-based index `(n - 1) / 2`. This is an
order-statistic element, not necessarily the arithmetic average of the
two middle prices.

#### Kth Most Profitable Product

Returns the product at rank `k` when products are ordered by descending
expected profit.

The implementation can use a partition-based Quickselect approach:

1.  Partition the current range around a pivot.
2.  Compare the pivot's final index with the target index.
3.  Continue only in the partition containing the target.
4.  Stop when the pivot reaches the target position.

**Complexity:**

-   Expected time: `O(n)`
-   Worst-case time: `O(n²)`
-   Additional space: generally `O(1)` for an iterative in-place
    implementation, excluding implementation-specific recursion stack
    usage.

Selection is useful when only one ranked element is needed. A full sort
generally costs `O(n log n)`, while Quickselect has expected `O(n)`
time.

### 4. 0/1 Knapsack Dynamic Programming

The Knapsack module chooses products to maximize expected profit without
exceeding a capacity `W`.

Each product can either be selected once or not selected. Products
cannot be divided.

#### State definition

Let:

`dp[i][w]`

represent the maximum expected profit achievable using the first `i`
products with a capacity of `w`.

For `n` products and capacity `W`, the table has:

`(n + 1) x (W + 1)` cells.

The extra row and column represent the base cases:

-   Zero products available.
-   Zero capacity available.

Both base cases have a profit of zero.

#### Recurrence

Let the current product have weight `weight` and expected profit
`profit`.

If the product is too heavy:

``` text
dp[i][w] = dp[i - 1][w]
```

Otherwise, choose the better of skipping or taking it:

``` text
dp[i][w] = max(
    dp[i - 1][w],
    profit + dp[i - 1][w - weight]
)
```

The previous row is used when taking a product to ensure that the same
product is not selected more than once.

#### Result and reconstruction

The maximum profit is stored in:

``` text
dp[n][W]
```

The implementation then walks backward through the DP table:

-   If `dp[i][w]` differs from `dp[i - 1][w]`, the current product was
    selected in the reconstructed optimal solution.
-   Add that product to the result.
-   Subtract its weight from the remaining capacity.
-   Continue with the previous product.

The result is represented by `KnapsackResult`, which contains:

-   `maxProfit`
-   `totalWeight`
-   `selectedProducts`

If multiple optimal selections exist, the reconstruction returns one
optimal selection.

**Complexity:**

-   Time: `O(nW)` for table construction, plus `O(n)` reconstruction.
-   Space: `O(nW)` for the DP table.

The running time depends on the numeric capacity `W`, not only on the
number of products. This is called pseudo-polynomial time.

------------------------------------------------------------------------

## Benchmarking

The benchmark module measures how long the sorting algorithms take to
process datasets of different sizes.

### Dataset sizes

  Dataset file             Expected number of products
  ---------------------- -----------------------------
  `products100.csv`                                100
  `products1000.csv`                             1,000
  `products10000.csv`                           10,000
  `products100000.csv`                         100,000

### Algorithms compared

For each dataset, the program measures:

-   Merge Sort by price.
-   Randomized QuickSort by price.
-   Merge Sort by expected profit.
-   Randomized QuickSort by expected profit.

### Measurement method

The generic benchmark function uses `std::chrono`:

1.  Record the start time.
2.  Execute the supplied algorithm.
3.  Record the end time.
4.  Calculate the elapsed duration in microseconds.

The benchmark uses separate copies of the original dataset for the two
algorithms. Copying and loading happen before the timed operation, so
the measured duration focuses on sorting.

### Interpreting results

The benchmark output is experimental evidence, not a proof of
theoretical complexity.

Results can vary because of:

-   CPU load and background processes.
-   Compiler optimization settings.
-   Random pivot selection.
-   Dataset ordering and duplicate values.
-   Measurement overhead, especially for small datasets.

For a more reliable report, run each test several times and compare the
median or average runtime. Use the same compiler, optimization flags,
machine, and datasets for all comparisons.

------------------------------------------------------------------------

## CSV Dataset Format

The CSV files must match the format expected by `loadProducts()` in
`storage.h`.

The logical product fields are:

``` text
ProductID,Price,Weight,Priority,ExpectedProfit
```

Example record:

``` csv
1,500,4,2,40
2,300,5,3,50
3,700,6,1,65
4,200,3,4,30
```

Check the implementation of `loadProducts()` to confirm whether it
expects a header row, how it handles malformed records, and whether it
expects commas or another delimiter. The example above illustrates the
field order; it does not replace the parser's actual requirements.

Place the dataset files in the working directory from which you run the
executable, unless `storage.h` uses explicit file paths.

------------------------------------------------------------------------

## Requirements

-   A C++ compiler with C++17 support.
-   Standard C++ library.
-   The project header files listed in [Project
    Structure](#project-structure).
-   The four CSV datasets.

The examples below use `g++` from MinGW/MSYS2 or another compatible GCC
installation.

## Build and Run

Open a terminal in the project directory.

Compile:

``` powershell
g++ -std=c++17 -O2 main.cpp -o main.exe
```

Run:

``` powershell
.\main.exe
```

If the compiler reports an error, check that:

-   Every included header exists.
-   Function names and signatures match the calls in `main.cpp`.
-   Shared comparator functions are not defined more than once.
-   `storage.h` provides the `loadProducts()` function.
-   The CSV files are in the expected working directory.

For debugging, you can compile without optimization and enable warnings:

``` powershell
g++ -std=c++17 -Wall -Wextra -g main.cpp -o main.exe
```

------------------------------------------------------------------------

## How to Use the Program

When the executable starts, it displays a menu similar to:

``` text
========================================
 SMART RESOURCE ALLOCATION & OPTIMIZATION
========================================
1. Sorting Algorithms
2. Selection Algorithms
3. Knapsack Optimization
4. Benchmark Algorithms
0. Exit
========================================
Enter your choice:
```

### Option 1 --- Sorting

1.  Enter a dataset filename, such as `products100.csv`.
2.  Choose Merge Sort or Randomized QuickSort.
3.  Choose Price or Expected Profit.
4.  The program displays the sorted products.

### Option 2 --- Selection

1.  Enter a dataset filename.
2.  Choose kth cheapest, median price, or kth most profitable.
3.  Enter `k` when the selected operation requires it.
4.  The program displays the selected product.

`k` is one-based: the first ranked element is `k = 1`. It must be within
the dataset size.

### Option 3 --- Knapsack

1.  Enter a dataset filename.
2.  Enter the capacity `W`.
3.  The program displays maximum expected profit, total selected weight,
    and the selected products.

### Option 4 --- Benchmark

The program loads each configured dataset and prints sorting runtimes
for both sorting algorithms, first by price and then by expected profit.

### Option 0 --- Exit

Terminates the application.

------------------------------------------------------------------------

## Complexity Summary

  -------------------------------------------------------------------------------------------
  Algorithm                            Best case      Average /     Worst case    Extra space
                                                       Expected                
  ------------------- -------------------------- -------------- -------------- --------------
  Merge Sort                        `O(n log n)`   `O(n log n)`   `O(n log n)`         `O(n)`

  Randomized                        `O(n log n)`   `O(n log n)`        `O(n²)`       Expected
  QuickSort                                            expected                    `O(log n)`
                                                                                        stack

  Quickselect-style     Implementation-dependent         `O(n)`        `O(n²)` Usually `O(1)`
  Selection                                            expected                     iterative

  0/1 Knapsack DP                        `O(nW)`        `O(nW)`        `O(nW)`        `O(nW)`
  -------------------------------------------------------------------------------------------

Here, `n` is the number of products and `W` is the Knapsack capacity.

------------------------------------------------------------------------

## Implementation Notes and Limitations

-   Randomized QuickSort has an `O(n²)` worst case despite its expected
    `O(n log n)` performance.
-   The benchmark currently measures sorting operations; it does not
    benchmark selection or Knapsack.
-   A single benchmark run is not enough to make a strong performance
    claim. Repeated measurements are recommended.
-   The Knapsack DP table can consume substantial memory when `W` is
    very large.
-   The median operation returns a product at a middle rank. It does not
    calculate an average price for an even-sized dataset.
-   If two products have the same comparison key, their relative
    ordering or which tied product is selected may depend on the
    algorithm's partition and tie-handling behavior.
-   CSV parsing behavior depends on the actual implementation of
    `loadProducts()`.

## Possible Improvements

-   Repeat benchmark runs and report average and median execution times.
-   Export benchmark results to CSV for charts and report preparation.
-   Benchmark selection algorithms against full sorting.
-   Add input validation for filenames, capacities, and numeric input.
-   Add a compact Knapsack DP-table display for small datasets.
-   Use a one-dimensional DP table to reduce Knapsack memory to `O(W)`
    if full-table reconstruction is redesigned appropriately.
-   Add deterministic random seeds for reproducible benchmark
    experiments.
-   Add automated tests for sorting order, selection ranks, and Knapsack
    optimality.

------------------------------------------------------------------------

## Academic Context

**Course:** Algorithm Design and Analysis\
**Project:** Smart Resource Allocation & Optimization\
**Language:** C++\
**Core topics:** Divide and Conquer, Randomized Algorithms, Selection,
Dynamic Programming, and Empirical Algorithm Analysis.

This README describes the intended integrated project structure and
behavior. Confirm implementation-specific details against the current
source files before submitting the project.
