#include <iostream>
#include <vector>
#include <ctime>
#include <string>
#include "selection.h"
#include "product.h"
#include "sorting.h"
#include "knapsack.h"
#include "benchmark.h"
#include "storage.h"

using namespace std;

// ==========================================
// Display Functions
// ==========================================

void displayProducts(const vector<product>& items) {

    cout << "\nID\tPrice\tWeight\tPriority\tProfit\n";
    cout << "--------------------------------------------------\n";

    for (const product& p : items) {
        cout << p.ProductID << "\t"
             << p.Price << "\t"
             << p.Weight << "\t"
             << p.Priority << "\t\t"
             << p.ExpectedProfit << endl;
    }
}

void displayProduct(const product& p) {

    cout << "\nProduct ID: " << p.ProductID
         << "\nPrice: " << p.Price
         << "\nWeight: " << p.Weight
         << "\nPriority: " << p.Priority
         << "\nExpected Profit: " << p.ExpectedProfit
         << endl;
}

// ==========================================
// Load Dataset
// ==========================================

vector<product> getDataset() {

    string filename;

    cout << "\nEnter dataset filename (example: products100.csv): ";
    cin >> filename;

    vector<product> items = loadProducts(filename);

    if (items.empty()) {
        throw runtime_error("Dataset is empty.");
    }

    cout << "\nLoaded " << items.size() << " products successfully.\n";

    return items;
}

// ==========================================
// 1. Sorting
// ==========================================

void sortingMenu() {

    vector<product> items = getDataset();

    int algorithm, criterion;

    cout << "\nChoose Sorting Algorithm:\n";
    cout << "1. Merge Sort\n";
    cout << "2. Randomized QuickSort\n";
    cout << "Choice: ";
    cin >> algorithm;

    cout << "\nChoose Sorting Criterion:\n";
    cout << "1. Price\n";
    cout << "2. Expected Profit\n";
    cout << "Choice: ";
    cin >> criterion;

    if (algorithm < 1 || algorithm > 2 ||
        criterion < 1 || criterion > 2) {
        cout << "Invalid choice.\n";
        return;
    }

    if (algorithm == 1) {

        if (criterion == 1) {
            mergeSort(items, 0, (int)items.size() - 1, byPrice);
        }
        else {
            mergeSort(items, 0, (int)items.size() - 1, byProfit);
        }
    }
    else {

        if (criterion == 1) {
            randomizedQuickSort(items, 0, (int)items.size() - 1, byPrice);
        }
        else {
            randomizedQuickSort(items, 0, (int)items.size() - 1, byProfit);
        }
    }

    cout << "\nSorted Products:\n";
    displayProducts(items);
}

// ==========================================
// 2. Selection
// ==========================================

void selectionMenu() {

    vector<product> items = getDataset();

    int choice;

    cout << "\nSelection Operations:\n";
    cout << "1. Kth Cheapest Product\n";
    cout << "2. Median Price Product\n";
    cout << "3. Kth Most Profitable Product\n";
    cout << "Choice: ";
    cin >> choice;

    product result;

    if (choice == 1) {

        int k;
        cout << "Enter k: ";
        cin >> k;

        if (k < 1 || k > (int)items.size()) {
            cout << "Invalid k.\n";
            return;
        }

        result = kthCheapest(items, k);
    }
    else if (choice == 2) {

        result = medianPrice(items);
    }
    else if (choice == 3) {

        int k;
        cout << "Enter k: ";
        cin >> k;

        if (k < 1 || k > (int)items.size()) {
            cout << "Invalid k.\n";
            return;
        }

        result = kthMostProfitable(items, k);
    }
    else {
        cout << "Invalid choice.\n";
        return;
    }

    cout << "\nSelection Result:\n";
    displayProduct(result);
}

// ==========================================
// 3. Knapsack
// ==========================================

void knapsackMenu() {

    vector<product> items = getDataset();

    int capacity;

    cout << "\nEnter Knapsack Capacity: ";
    cin >> capacity;

    if (capacity < 0) {
        cout << "Capacity cannot be negative.\n";
        return;
    }

    KnapsackResult result = knapsack(items, capacity);

    cout << "\n========== KNAPSACK RESULT ==========\n";

    cout << "Capacity: " << capacity << endl;
    cout << "Maximum Expected Profit: " << result.maxProfit << endl;
    cout << "Total Weight: " << result.totalWeight << endl;

    cout << "\nSelected Products:\n";

    displayProducts(result.selectedProducts);

    cout << "=====================================\n";
}

// ==========================================
// 4. Benchmark
// ==========================================

void benchmarkMenu() {

    vector<string> files = {
        "products100.csv",
        "products1000.csv",
        "products10000.csv",
        "products100000.csv"
    };

    cout << "\n========== BENCHMARK RESULTS ==========\n";

    cout << "\nSORTING BY PRICE\n";
    cout << "Dataset\t\tMerge Sort\tQuickSort\n";

    for (const string& filename : files) {

        try {
            vector<product> items = loadProducts(filename);

            vector<product> mergeData = items;
            vector<product> quickData = items;

            // Copying happens before timing
            long long mergeTime = benchmark([&]() {
                mergeSort(mergeData, 0, (int)mergeData.size() - 1, byPrice);
            });

            long long quickTime = benchmark([&]() {
                randomizedQuickSort(quickData, 0, (int)quickData.size() - 1, byPrice);
            });

            cout << items.size() << "\t\t"
                 << mergeTime << " us\t"
                 << quickTime << " us\n";
        }
        catch (const exception& e) {
            cout << filename << ": " << e.what() << endl;
        }
    }

    cout << "\nSORTING BY EXPECTED PROFIT\n";
    cout << "Dataset\t\tMerge Sort\tQuickSort\n";

    for (const string& filename : files) {

        try {
            vector<product> items = loadProducts(filename);

            vector<product> mergeData = items;
            vector<product> quickData = items;

            long long mergeTime = benchmark([&]() {
                mergeSort(mergeData, 0, (int)mergeData.size() - 1, byProfit);
            });

            long long quickTime = benchmark([&]() {
                randomizedQuickSort(quickData, 0, (int)quickData.size() - 1, byProfit);
            });

            cout << items.size() << "\t\t"
                 << mergeTime << " us\t"
                 << quickTime << " us\n";
        }
        catch (const exception& e) {
            cout << filename << ": " << e.what() << endl;
        }
    }

    cout << "\n=======================================\n";
}

// ==========================================
// Main Menu
// ==========================================

int main() {

    srand((unsigned int)time(nullptr));

    int choice;

    do {

        cout << "\n";
        cout << "========================================\n";
        cout << " SMART RESOURCE ALLOCATION & OPTIMIZATION\n";
        cout << "========================================\n";

        cout << "1. Sorting Algorithms\n";
        cout << "2. Selection Algorithms\n";
        cout << "3. Knapsack Optimization\n";
        cout << "4. Benchmark Algorithms\n";
        cout << "0. Exit\n";

        cout << "========================================\n";
        cout << "Enter your choice: ";

        cin >> choice;

        try {

            switch (choice) {

                case 1:
                    sortingMenu();
                    break;

                case 2:
                    selectionMenu();
                    break;

                case 3:
                    knapsackMenu();
                    break;

                case 4:
                    benchmarkMenu();
                    break;

                case 0:
                    cout << "\nExiting program. Goodbye!\n";
                    break;

                default:
                    cout << "\nInvalid choice. Try again.\n";
            }
        }
        catch (const exception& e) {
            cout << "\nError: " << e.what() << endl;
        }

    } while (choice != 0);

    return 0;
}