#ifndef sorting_H
#define sorting_H
#include <vector>
#include <utility>
#include <cstdlib>
#include "product.h"

using namespace std;




template <typename Compare>
void merge(vector<product>& arr, int left, int mid, int right, Compare cmp){

    vector<product> temp;

    int i = left;
    int j = mid + 1;

    while(i <= mid && j <= right){
        if (!cmp(arr[j], arr[i])){
            temp.push_back(arr[i]);
            i++;
        }
        else{
            temp.push_back(arr[j]);
            j++;
        }

    }

    while (i <= mid)
    {
        temp.push_back(arr[i]);
        i++;
    }

    while (j <= right)
    {
        temp.push_back(arr[j]);
        j++;
    }
    
    for (int x = 0; x < temp.size(); x++)
    {
        arr[left + x] = temp[x];
    }
    
}

template <typename Compare>
void mergeSort(vector<product>& arr, int left, int right, Compare cmp) {

    // Base case
    if(left >= right){
        return;
    }
    // Find middle
    int mid = left + (right - left) / 2;
    // Sort left half
    mergeSort(arr, left, mid, cmp);
    // Sort right half
    mergeSort(arr, mid + 1, right, cmp);
    // Merge both halves
    merge(arr, left, mid, right, cmp);
}


//---------------------------------------------------------------------------------------//

template <typename Compare>
int randomizedPartition(vector<product>& arr, int low, int high, Compare cmp){
    int randomIndex = low + rand() % (high - low + 1);
    swap(arr[randomIndex], arr[high]);

    product pivot = arr[high];
    int i = low - 1;
    for (int j = low; j < high; j++) {
    if (!cmp(pivot, arr[j])) {
        i++;
        swap(arr[i], arr[j]);
        }
    }

    swap(arr[i + 1], arr[high]);

    return i + 1;

}


template <typename Compare>
void randomizedQuickSort(vector<product>& arr, int low, int high, Compare cmp) {

    // Base case
    if(low >= high)
        return;    

    // Get pivot position
    int pivotIndex = randomizedPartition(arr, low, high, cmp);

    // Sort left partition
    randomizedQuickSort(arr, low, pivotIndex - 1, cmp);

    // Sort right partition
    randomizedQuickSort(arr, pivotIndex + 1, high, cmp);
  
}




#endif