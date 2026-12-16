#include <iostream>
#include <vector>
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include "selection.h"
using namespace std;

vector<product> makeTestProducts(int n) {
	vector<product> v(n);
	for (int i = 0; i < n; i++) {
		v[i].ProductID = i + 1;
		v[i].Price = rand() % 50 + 1;
		v[i].Weight = rand() % 20 + 1;
		v[i].Priority = rand() % 5 + 1;
		v[i].ExpectedProfit = rand() % 50 + 1;
	}
	return v;
}

// بتختبر dataset واحد بحجم n، وترجّع عدد الأخطاء
int testOne(int n) {
	vector<product> items = makeTestProducts(n);
	int errors = 0;

	// الترتيب الكامل بالسعر وبالربح (للمقارنة)
	vector<product> byP = items;
	sort(byP.begin(), byP.end(), byPrice);
	vector<product> byR = items;
	sort(byR.begin(), byR.end(), byProfit);

	// 1) kth cheapest لكل k
	for (int k = 1; k <= n; k++) {
		if (kthCheapest(items, k).Price != byP[k - 1].Price) {
			cout << "  ERROR kthCheapest: n=" << n << " k=" << k << endl;
			errors++;
		}
	}

	// 2) median
	if (medianPrice(items).Price != byP[(n - 1) / 2].Price) {
		cout << "  ERROR medianPrice: n=" << n << endl;
		errors++;
	}

	// 3) kth most profitable لكل k (من الأعلى)
	for (int k = 1; k <= n; k++) {
		if (kthMostProfitable(items, k).ExpectedProfit != byR[n - k].ExpectedProfit) {
			cout << "  ERROR kthMostProfitable: n=" << n << " k=" << k << endl;
			errors++;
		}
	}

	return errors;
}

int main()
{
	srand(time(0));

	int sizes[] = { 1, 2, 5, 10, 11, 100, 1000 };
	int totalErrors = 0;

	for (int n : sizes) {
		int e = testOne(n);
		cout << "n = " << n << " -> " << (e == 0 ? "PASS" : "FAIL") << endl;
		totalErrors += e;
	}

	cout << (totalErrors == 0 ? "ALL TESTS PASSED" : "SOME TESTS FAILED") << endl;
	return 0;
}