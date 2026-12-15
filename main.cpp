#include <iostream>
using namespace std;
   class product  
    {
        public:
        int ProductID;
        int Price;
        int Weight;
        int Priority;
        int ExpectedProfit;

        void set_ProductID(int num){
            ProductID = num;
        }
    };


int main() {
    
 
    product hamda;

    hamda.set_ProductID(10);

    cout << hamda.ProductID;
    
  
    
    return 0;
}