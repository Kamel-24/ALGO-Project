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

	// ID, Price, Weight, Priority, Profit
	vector<product> items = loadProducts("products100000.csv");


	product a = kthCheapest(items, 50);
	cout << "2nd cheapest: ID " << a.ProductID << " (price " << a.Price << ")" << endl;      // ID 5, 20

	product m = medianPrice(items);
	cout << "median price: " << m.Price << endl;                                             // 30

	product p1 = kthMostProfitable(items, 1);
	cout << "1st most profitable: ID " << p1.ProductID << " (profit " << p1.ExpectedProfit << ")" << endl;  // ID 2, 90

	product p2 = kthMostProfitable(items, 2);
	cout << "2nd most profitable: ID " << p2.ProductID << " (profit " << p2.ExpectedProfit << ")" << endl;  // ID 4, 60

	return 0;
}