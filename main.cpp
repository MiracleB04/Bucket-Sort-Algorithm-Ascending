#include <iostream>
#include <vector>
#include <algorithm> // only for std::max_element, not sorting
using namespace std;

int comparisons = 0;
int swaps = 0;

// Insertion sort for each bucket
void insertionSort(vector<int>& bucket) {
    for (size_t i = 1; i < bucket.size(); i++) {
        int key = bucket[i];
        int j = i - 1;
        while (j >= 0 && bucket[j] > key) {
            comparisons++;
            bucket[j + 1] = bucket[j];
            swaps++;
            j--;
        }
        bucket[j + 1] = key;
    }
}

void bucketSort(vector<int>& arr) {
    if (arr.empty()) return;

    int maxVal = *max_element(arr.begin(), arr.end());
    int bucketCount = arr.size();
    vector<vector<int>> buckets(bucketCount);

    // Distribute elements into buckets
    for (int num : arr) {
        int index = (bucketCount * num) / (maxVal + 1);
        buckets[index].push_back(num);
    }

    // Sort each bucket and merge
    arr.clear();
    for (auto& bucket : buckets) {
        insertionSort(bucket);
        for (int num : bucket) {
            arr.push_back(num);
        }
    }
}

int main() {
    vector<int> arr = {42, 32, 33, 52, 37, 47, 51};
    
    cout << "Original list: ";
    for (int num : arr) cout << num << " ";
    cout << endl;

    bucketSort(arr);

    cout << "Sorted list (ascending): ";
    for (int num : arr) cout << num << " ";
    cout << endl;

    cout << "Total comparisons: " << comparisons << endl;
    cout << "Total swaps: " << swaps << endl;

    return 0;
}