
#ifndef knapsack_H
#define knapsack_H

#include <vector>
#include <algorithm>
#include <iostream>
#include <algorithm>
#include "product.h"

using namespace std;

// Stores the complete Knapsack result
struct KnapsackResult {
    int maxProfit;
    int totalWeight;
    vector<product> selectedProducts;
};

KnapsackResult knapsack(const vector<product>& items, int W) {

    int n = items.size();

    vector<vector<int>> dp(n + 1, vector<int>(W + 1, 0));

    // Build the DP table
    for (int i = 1; i <= n; i++) {

        int weight = items[i - 1].Weight;
        int profit = items[i - 1].ExpectedProfit;

        for (int w = 0; w <= W; w++) {

            if (weight > w) {
                dp[i][w] = dp[i - 1][w];
            }
            else {
                dp[i][w] = max(
                    dp[i - 1][w],
                    profit + dp[i - 1][w - weight]
                );
            }
        }
    }

    // Reconstruct selected products
    KnapsackResult result;
    result.maxProfit = dp[n][W];
    result.totalWeight = 0;

    int w = W;

    for (int i = n; i > 0; i--) {

        // Product was selected
        if (dp[i][w] != dp[i - 1][w]) {

            result.selectedProducts.push_back(items[i - 1]);

            result.totalWeight += items[i - 1].Weight;

            w -= items[i - 1].Weight;
        }
    }

    reverse(
        result.selectedProducts.begin(),
        result.selectedProducts.end()
    );

    return result;
}

#endif
