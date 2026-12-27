#include <iostream>
#include <vector>
#include <ctime>
#include <fstream>
#include <algorithm>

using namespace std;

// Generate numbers without using random libraries
void generateArray(vector<int>& arr) {
    for (int i = 0; i < arr.size(); i++) {
        arr[i] = (i * 37 + 19) % 100003;
    }
}

// Linear Search
int linearSearch(vector<int> arr, int key) {
    for (int i = 0; i < arr.size(); i++) {
        if (arr[i] == key)
            return i;
    }
    return -1;
}

// Binary Search (array must be sorted)
int binarySearch(vector<int> arr, int key) {
    int low = 0;
    int high = arr.size() - 1;

    while (low <= high) {
        int mid = low + (high - low) / 2;

        if (arr[mid] == key)
            return mid;
        else if (arr[mid] < key)
            low = mid + 1;
        else
            high = mid - 1;
    }

    return -1;
}

// Insertion Sort
void insertionSort(vector<int>& arr) {
    for (int i = 1; i < arr.size(); i++) {
        int key = arr[i];
        int j = i - 1;

        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }

        arr[j + 1] = key;
    }
}

// Selection Sort
void selectionSort(vector<int>& arr) {
    for (int i = 0; i < arr.size() - 1; i++) {
        int minIndex = i;

        for (int j = i + 1; j < arr.size(); j++) {
            if (arr[j] < arr[minIndex])
                minIndex = j;
        }

        int temp = arr[i];
        arr[i] = arr[minIndex];
        arr[minIndex] = temp;
    }
}

// Count comparisons in Insertion Sort
long long countInsertionComparisons(vector<int> arr) {
    long long comparisons = 0;

    for (int i = 1; i < arr.size(); i++) {
        int key = arr[i];
        int j = i - 1;

        while (j >= 0) {
            comparisons++;

            if (arr[j] > key) {
                arr[j + 1] = arr[j];
                j--;
            } else {
                break;
            }
        }

        arr[j + 1] = key;
    }

    return comparisons;
}

// Standard sort function
void standardSort(vector<int>& arr) {
    sort(arr.begin(), arr.end());
}

// Measure time in milliseconds
double measureTime(void (*function)(vector<int>&), vector<int> arr) {
    clock_t start = clock();
    function(arr);
    clock_t finish = clock();

    return (double)(finish - start) * 1000 / CLOCKS_PER_SEC;
}

int main() {
    ofstream file("times.csv");

    if (!file) {
        cout << "Could not create times.csv";
        return 1;
    }

    file << "Algorithm,Array Size,Queries,Time (ms)\n";

    // Q1: Linear and Binary Search for 1 million queries
    int n = 1000;
    int queries = 1000000;

    vector<int> searchArray(n);

    for (int i = 0; i < n; i++)
        searchArray[i] = i;

    clock_t start = clock();

    for (int i = 0; i < queries; i++) {
        int key = i % (n + 1);
        linearSearch(searchArray, key);
    }

    clock_t finish = clock();
    double linearTime = (double)(finish - start) * 1000 / CLOCKS_PER_SEC;

    start = clock();

    for (int i = 0; i < queries; i++) {
        int key = i % (n + 1);
        binarySearch(searchArray, key);
    }

    finish = clock();
    double binaryTime = (double)(finish - start) * 1000 / CLOCKS_PER_SEC;

    file << "Linear Search," << n << "," << queries << "," << linearTime << "\n";
    file << "Binary Search," << n << "," << queries << "," << binaryTime << "\n";

    cout << "Searching benchmark completed.\n";

    // Q2: Benchmark Insertion Sort, Selection Sort and std::sort
    int sizes[] = {1000, 2000, 5000, 10000};

    for (int s = 0; s < 4; s++) {
        n = sizes[s];

        vector<int> original(n);
        generateArray(original);

        vector<int> arr1 = original;
        double insertionTime = measureTime(insertionSort, arr1);

        vector<int> arr2 = original;
        double selectionTime = measureTime(selectionSort, arr2);

        vector<int> arr3 = original;
        double standardTime = measureTime(standardSort, arr3);

        file << "Insertion Sort," << n << ",0," << insertionTime << "\n";
        file << "Selection Sort," << n << ",0," << selectionTime << "\n";
        file << "std::sort," << n << ",0," << standardTime << "\n";

        cout << "Sorting completed for size " << n << "\n";
    }

    // Q3: Count insertion sort comparisons
    n = 1000;

    vector<int> sortedArray(n);
    vector<int> reverseArray(n);
    vector<int> randomArray(n);

    for (int i = 0; i < n; i++) {
        sortedArray[i] = i;
        reverseArray[i] = n - i;
        randomArray[i] = (i * 37 + 19) % 1003;
    }

    ofstream comparisonFile("comparisons.csv");

    comparisonFile << "Input Type,Array Size,Comparisons\n";
    comparisonFile << "Sorted," << n << ","
                   << countInsertionComparisons(sortedArray) << "\n";
    comparisonFile << "Reverse," << n << ","
                   << countInsertionComparisons(reverseArray) << "\n";
    comparisonFile << "Generated," << n << ","
                   << countInsertionComparisons(randomArray) << "\n";

    file.close();
    comparisonFile.close();

    cout << "\nAll tasks completed.\n";
    cout << "Results saved in times.csv and comparisons.csv\n";

    return 0;
}
