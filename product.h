#ifndef product_H
#define product_H
#include <random>
#include <vector>
using namespace std;



struct product
{
    int ProductID;
    int Price;
    int Weight;
    int Priority;
    int ExpectedProfit;

};

std::vector<product> genrateproducts(int n){

    vector<product> products;

    random_device rd;
    mt19937 gen(rd());

    uniform_int_distribution<> price(100, 10000);
    uniform_int_distribution<> weight(1, 100);
    uniform_int_distribution<> priority(1, 5);
    uniform_int_distribution<> profit(50, 15000);


    for(int i=0 ; i < n; i++){
        product p;

        p.ProductID = i + 1;
        p.Price = price(gen);
        p.Weight = weight(gen);
        p.Priority = priority(gen);
        p.ExpectedProfit = profit(gen);


        products.push_back(p);

    }
    
return products;

}




 
#endif