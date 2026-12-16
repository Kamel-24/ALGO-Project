#ifndef product_H
#define product_H
 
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

#endif