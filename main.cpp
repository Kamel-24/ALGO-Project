#include <iostream>
#include <vector>
#include <ctime>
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
	// vector<product> items = loadProducts("products100000.csv");


	// product a = kthCheapest(items, 50);
	// cout << "2nd cheapest: ID " << a.ProductID << " (price " << a.Price << ")" << endl;      // ID 5, 20

	// product m = medianPrice(items);
	// cout << "median price: " << m.Price << endl;                                             // 30

	// product p1 = kthMostProfitable(items, 1);
	// cout << "1st most profitable: ID " << p1.ProductID << " (profit " << p1.ExpectedProfit << ")" << endl;  // ID 2, 90

	// product p2 = kthMostProfitable(items, 2);
	// cout << "2nd most profitable: ID " << p2.ProductID << " (profit " << p2.ExpectedProfit << ")" << endl;  // ID 4, 60
    vector<product> items = loadProducts("products100.csv");
    vector<product> mergePrice = items;
    vector<product> mergeProfit = items;
    vector<product> quickPrice = items;
    vector<product> quickProfit = items;

    // Merge Sort

    long long duration = benchmark([&](){mergeSort(mergePrice, 0, mergePrice.size() - 1, byPrice);});
    
    mergeSort(mergeProfit, 0, mergeProfit.size() - 1, byProfit);

    // Randomized QuickSort
    randomizedQuickSort(quickPrice, 0, quickPrice.size() - 1, byPrice);
    randomizedQuickSort(quickProfit, 0, quickProfit.size() - 1, byProfit);

    // for (const auto& p : mergePrice)
    // cout << p.ProductID << " Price: " << p.Price << " || ";
     cout << endl << duration; 
    
    // cout << endl;

    // for (const auto& p : mergeProfit)
    // cout << p.ProductID << " profit: " << p.ExpectedProfit << " || ";


    // cout << endl;

    // for (const auto& p : quickPrice)
    // cout << p.ProductID << " price: " << p.Price << " || ";

    // cout << endl;

    // for (const auto& p : quickProfit)
    // cout << p.ProductID << " profit: " << p.ExpectedProfit << " || ";

    // cout << endl << duration; 

	return 0;
}