/*
    5. Implement Heapsort (Increasing/Decreasing order).
*/

#include <iostream>
#include <vector>
using namespace std;

// heapify for max-heap
void heapifyMax(vector<int> &arr, int n, int i)
{
    int largest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < n && arr[left] > arr[largest])
        largest = left;
    if (right < n && arr[right] > arr[largest])
        largest = right;

    if (largest != i)
    {
        swap(arr[i], arr[largest]);
        heapifyMax(arr, n, largest);
    }
}

// heapify for min-heap
void heapifyMin(vector<int> &arr, int n, int i)
{
    int smallest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < n && arr[left] < arr[smallest])
        smallest = left;
    if (right < n && arr[right] < arr[smallest])
        smallest = right;

    if (smallest != i)
    {
        swap(arr[i], arr[smallest]);
        heapifyMin(arr, n, smallest);
    }
}

void heapSortIncreasing(vector<int> &arr)
{
    int n = arr.size();

    // build max heap
    for (int i = n / 2 - 1; i >= 0; i--)
        heapifyMax(arr, n, i);

    // extract elements
    for (int i = n - 1; i > 0; i--)
    {
        swap(arr[0], arr[i]);
        heapifyMax(arr, i, 0);
    }
}

void heapSortDecreasing(vector<int> &arr)
{
    int n = arr.size();

    // build min heap
    for (int i = n / 2 - 1; i >= 0; i--)
        heapifyMin(arr, n, i);

    // extract elements
    for (int i = n - 1; i > 0; i--)
    {
        swap(arr[0], arr[i]);
        heapifyMin(arr, i, 0);
    }
}

int main()
{
    vector<int> arr = {12, 3, 5, 7, 19, 1};

    vector<int> inc = arr;
    vector<int> dec = arr;

    heapSortIncreasing(inc);
    heapSortDecreasing(dec);

    cout << "HeapSort (Increasing): ";
    for (int x : inc)
        cout << x << " ";
    cout << "\n";

    cout << "HeapSort (Decreasing): ";
    for (int x : dec)
        cout << x << " ";
    cout << "\n";

    return 0;
}
