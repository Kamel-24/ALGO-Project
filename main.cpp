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



int main()
{

	// // ID, Price, Weight, Priority, Profit
	// vector<string> files = {
    // "products100.csv",
    // "products1000.csv",
    // "products10000.csv",
    // "products100000.csv"
    // };

    

    // cout << "dataset || Merge Sort  ||  QuickSort" << endl;
    // for (int i =0 ; i<=3 ; i++){
        
    // vector<product> items = loadProducts(files[i]);
    // vector<product> mergePrice = items;
    // vector<product> quickPrice = items;
    
    // int dataset = items.size();
    
    // long long mergetime = benchmark([&](){mergeSort(mergePrice, 0, mergePrice.size() - 1, byPrice);});
    // long long quicktime = benchmark([&](){randomizedQuickSort(quickPrice, 0, quickPrice.size() - 1, byPrice);});
    
    // cout << dataset<< "  ||  "<< mergetime <<"  ||  "<< quicktime << endl;

    // }

     vector<product> items = {
        {1, 500, 4, 2, 40},
        {2, 300, 5, 3, 50},
        {3, 700, 6, 1, 65},
        {4, 200, 3, 4, 30}
    };

    int W = 10;

    KnapsackResult result = knapsack(items, W);

    cout << "Knapsack Capacity: " << W << endl;
    cout << "Maximum Profit: " << result.maxProfit << endl;
    cout << "Total Weight: " << result.totalWeight << endl;

    cout << "\nSelected Products:\n";

    for (const product& p : result.selectedProducts) {
        cout << "Product ID: " << p.ProductID
             << " | Weight: " << p.Weight
             << " | Profit: " << p.ExpectedProfit << endl;
    }

	return 0;
}