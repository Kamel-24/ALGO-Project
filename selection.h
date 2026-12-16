#pragma once
#include <cstddef>
#include <random>
#include <stdexcept>
#include <utility>
#include <vector>
#include "product.h"
using namespace std;




inline bool byPrice(const product& a, const product& b) {
	return a.Price < b.Price;
}


inline bool byProfit(const product& a, const product& b) {
	return a.ExpectedProfit < b.ExpectedProfit;
}



template <typename Compare>
int selectPartition(vector<product>& arr, int begin, int endd, Compare cmp) {

	int r = begin + rand() % (endd - begin + 1);
	swap(arr[begin], arr[r]);
	int i = begin;
	int j = endd;
	int pivotloc = i;

	while (true) {
		// arr[pivotloc] <= arr[j]  ==  !(arr[j] < arr[pivotloc])
		while (pivotloc != j && !cmp(arr[j], arr[pivotloc])) {
			j--;
		}
		if (pivotloc == j) { break; }
		else {
			swap(arr[pivotloc], arr[j]);
			pivotloc = j;
		}
		// arr[pivotloc] >= arr[i]  ==  !(arr[pivotloc] < arr[i])
		while (pivotloc != i && !cmp(arr[pivotloc], arr[i])) {
			i++;
		}
		if (pivotloc == i) { break; }
		else {
			swap(arr[pivotloc], arr[i]);
			pivotloc = i;
		}
	}
	return pivotloc;
}



template <typename Compare>
product quickSelection(vector<product>& arr, int l, int h, int k, Compare cmp) {
	if (l == h) return arr[l];

	int piv = selectPartition(arr, l, h, cmp);

	if (k == piv)      return arr[piv];
	else if (k < piv)  return quickSelection(arr, l, piv - 1, k, cmp);
	else               return quickSelection(arr, piv + 1, h, k, cmp);
}


inline product kthCheapest(vector<product> arr, int k) {
	return quickSelection(arr, 0, (int)arr.size() - 1, k - 1, byPrice);
}

inline product medianPrice(vector<product> arr) {
	int n = (int)arr.size();
	return quickSelection(arr, 0, n - 1, (n - 1) / 2, byPrice);
}

inline product kthMostProfitable(vector<product> arr, int k) {
	
	int n = (int)arr.size();
	return quickSelection(arr, 0, n - 1, n - k, byProfit);
}