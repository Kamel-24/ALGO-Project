#include <iostream>
#include <vector>
#include "product.h"
#include "sorting.h"
#include "selection.h"
#include "knapsack.h"
#include "benchmark.h"

using namespace std;


int main() {

    int n ;
    cin >> n;
    
 
   vector<product> products = genrateproducts(n);


   for(int i = 0; i<n ; i++){
    cout << products[i].ProductID << "|" << products[i].Priority << "|" << products[i].Price << "|" << products[i].Weight << "|" << endl;    

   }


    
  
    
    return 0;
}