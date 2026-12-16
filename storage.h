
#ifndef STORAGE_H
#define STORAGE_H

#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include "product.h"

inline void saveProducts(
    const vector<product>& products,
    const string& filename
) {
    ofstream file(filename);

    if (!file.is_open()) {
        throw runtime_error("Cannot open file for writing");
    }

    file << "ProductID,Price,Weight,Priority,ExpectedProfit\n";

    for (const auto& p : products) {
        file << p.ProductID << ","
             << p.Price << ","
             << p.Weight << ","
             << p.Priority << ","
             << p.ExpectedProfit << "\n";
    }

    file.close();
}

inline vector<product> loadProducts(const string& filename) {

    vector<product> products;
    ifstream file(filename);

    if (!file.is_open()) {
        throw runtime_error("Cannot open file for reading");
    }

    string line;
    getline(file, line); // Skip header

    while (getline(file, line)) {

        stringstream ss(line);
        string value;
        product p;

        getline(ss, value, ',');
        p.ProductID = stoi(value);

        getline(ss, value, ',');
        p.Price = stoi(value);

        getline(ss, value, ',');
        p.Weight = stoi(value);

        getline(ss, value, ',');
        p.Priority = stoi(value);

        getline(ss, value, ',');
        p.ExpectedProfit = stoi(value);

        products.push_back(p);
    }

    return products;
}

#endif
