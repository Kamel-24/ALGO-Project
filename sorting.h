#ifndef sorting_H
#define sorting_H

using namespace std;


void merge(vector<product>& arr,int left, int mid, int right){

    vector<product> temp;

    int i = left;
    int j = mid + 1;

    while(i <= mid && j <= right){
        if(arr[i].Price <= arr[j].Price){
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

void mergeSort(vector<product>& arr, int left, int right) {

    // Base case
    if(left >= right){
        return;
    }
    // Find middle
    int mid = left + (right - left) / 2;
    // Sort left half
    mergeSort(arr, left, mid);
    // Sort right half
    mergeSort(arr, mid + 1, right);
    // Merge both halves
    merge(arr, left, mid, right);
}


#endif