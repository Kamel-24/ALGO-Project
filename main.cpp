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
	srand(time(0));

	// ID, Price, Weight, Priority, Profit
	vector<product> items = {
		{1, 50, 5, 1, 20},
		{2, 10, 3, 2, 90},
		{3, 70, 8, 3, 15},
		{4, 30, 2, 1, 60},
		{5, 20, 4, 2, 40}
	};


	product a = kthCheapest(items, 2);
	cout << "2nd cheapest: ID " << a.ProductID << " (price " << a.Price << ")" << endl;      // ID 5, 20

	product m = medianPrice(items);
	cout << "median price: " << m.Price << endl;                                             // 30

	product p1 = kthMostProfitable(items, 1);
	cout << "1st most profitable: ID " << p1.ProductID << " (profit " << p1.ExpectedProfit << ")" << endl;  // ID 2, 90

	product p2 = kthMostProfitable(items, 2);
	cout << "2nd most profitable: ID " << p2.ProductID << " (profit " << p2.ExpectedProfit << ")" << endl;  // ID 4, 60

	return 0;
}