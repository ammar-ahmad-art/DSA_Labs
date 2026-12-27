#include <iostream>
#include <vector>
#include <algorithm>
#include <chrono>
#include <fstream>
#include <cstdlib>

using namespace std;
using namespace std::chrono;

// ---------------- MERGE SORT ----------------
void mergeParts(vector<int>& arr, int left, int mid, int right) {
    vector<int> temp;

    int i = left;
    int j = mid + 1;

    while (i <= mid && j <= right) {
        if (arr[i] <= arr[j]) {
            temp.push_back(arr[i]);
            i++;
        } else {
            temp.push_back(arr[j]);
            j++;
        }
    }

    while (i <= mid) {
        temp.push_back(arr[i]);
        i++;
    }

    while (j <= right) {
        temp.push_back(arr[j]);
        j++;
    }

    for (int k = 0; k < temp.size(); k++)
        arr[left + k] = temp[k];
}

void mergeSort(vector<int>& arr, int left, int right) {
    if (left >= right)
        return;

    int mid = left + (right - left) / 2;

    mergeSort(arr, left, mid);
    mergeSort(arr, mid + 1, right);
    mergeParts(arr, left, mid, right);
}

// ---------------- QUICK SORT HELPERS ----------------
// Pivot strategy: 1 = first, 2 = random, 3 = median-of-three

int medianOfThreeIndex(vector<int>& arr, int low, int high) {
    int mid = low + (high - low) / 2;

    if ((arr[low] <= arr[mid] && arr[mid] <= arr[high]) ||
        (arr[high] <= arr[mid] && arr[mid] <= arr[low]))
        return mid;

    if ((arr[mid] <= arr[low] && arr[low] <= arr[high]) ||
        (arr[high] <= arr[low] && arr[low] <= arr[mid]))
        return low;

    return high;
}

int partitionArray(vector<int>& arr, int low, int high, int pivotStrategy) {
    int pivotIndex;

    if (pivotStrategy == 1) {
        pivotIndex = low;
    } else if (pivotStrategy == 2) {
        pivotIndex = low + rand() % (high - low + 1);
    } else {
        pivotIndex = medianOfThreeIndex(arr, low, high);
    }

    int pivot = arr[pivotIndex];

    // Move the selected pivot to the last position.
    swap(arr[pivotIndex], arr[high]);

    int smaller = low - 1;

    for (int j = low; j < high; j++) {
        if (arr[j] <= pivot) {
            smaller++;
            swap(arr[smaller], arr[j]);
        }
    }

    swap(arr[smaller + 1], arr[high]);
    return smaller + 1;
}

void quickSort(vector<int>& arr, int low, int high, int pivotStrategy) {
    if (low < high) {
        int pivotPosition = partitionArray(arr, low, high, pivotStrategy);

        quickSort(arr, low, pivotPosition - 1, pivotStrategy);
        quickSort(arr, pivotPosition + 1, high, pivotStrategy);
    }
}

// ---------------- CHECK SORTING ----------------
bool isSorted(const vector<int>& arr) {
    for (int i = 1; i < arr.size(); i++) {
        if (arr[i] < arr[i - 1])
            return false;
    }

    return true;
}

// ---------------- MAIN PROGRAM ----------------
int main() {
    // Sorted input is used to show how pivot selection affects Quick Sort.
    // Keep sizes moderate because first-pivot Quick Sort has O(n^2) time
    // and deep recursion on already sorted input.
    int sizes[] = {500, 1000, 1500, 2000, 2500};
    int numberOfSizes = 5;

    ofstream file("lab5_results.csv");

    if (!file.is_open()) {
        cout << "Could not create lab5_results.csv\n";
        return 1;
    }

    file << "N,MergeSort_ms,Quick_First_ms,Quick_Random_ms,"
         << "Quick_MedianOfThree_ms,STDSort_ms\n";

    cout << "LAB 5: RECURSION AND DIVIDE-AND-CONQUER\n";
    cout << "Input: sorted in ascending order\n\n";

    cout << "N\tMerge Sort\tFirst Pivot\tRandom Pivot"
         << "\tMedian of 3\tstd::sort\n";

    for (int s = 0; s < numberOfSizes; s++) {
        int n = sizes[s];

        vector<int> original;

        for (int i = 1; i <= n; i++)
            original.push_back(i);

        vector<int> arr;
        double mergeTime, firstTime, randomTime, medianTime, stdTime;

        // Merge Sort
        arr = original;
        auto start = steady_clock::now();
        mergeSort(arr, 0, n - 1);
        auto finish = steady_clock::now();
        mergeTime = duration<double, milli>(finish - start).count();
        if (!isSorted(arr))
            cout << "Merge Sort verification failed!\n";

        // Quick Sort: first element as pivot
        arr = original;
        start = steady_clock::now();
        quickSort(arr, 0, n - 1, 1);
        finish = steady_clock::now();
        firstTime = duration<double, milli>(finish - start).count();
        if (!isSorted(arr))
            cout << "First-pivot Quick Sort verification failed!\n";

        // Quick Sort: random pivot
        arr = original;
        start = steady_clock::now();
        quickSort(arr, 0, n - 1, 2);
        finish = steady_clock::now();
        randomTime = duration<double, milli>(finish - start).count();
        if (!isSorted(arr))
            cout << "Random-pivot Quick Sort verification failed!\n";

        // Quick Sort: median-of-three pivot
        arr = original;
        start = steady_clock::now();
        quickSort(arr, 0, n - 1, 3);
        finish = steady_clock::now();
        medianTime = duration<double, milli>(finish - start).count();
        if (!isSorted(arr))
            cout << "Median-of-three Quick Sort verification failed!\n";

        // Compare with the C++ standard sort
        arr = original;
        start = steady_clock::now();
        sort(arr.begin(), arr.end());
        finish = steady_clock::now();
        stdTime = duration<double, milli>(finish - start).count();
        if (!isSorted(arr))
            cout << "std::sort verification failed!\n";

        cout << n << "\t"
             << mergeTime << "\t\t"
             << firstTime << "\t\t"
             << randomTime << "\t\t"
             << medianTime << "\t\t"
             << stdTime << endl;

        file << n << ","
             << mergeTime << ","
             << firstTime << ","
             << randomTime << ","
             << medianTime << ","
             << stdTime << "\n";
    }

    file.close();

    cout << "\nAll algorithms were checked for sorted output.\n";
    cout << "Benchmark results saved in lab5_results.csv\n";

    // Recurrence examples and Master Theorem results
    cout << "\n--- Recurrences and Master Theorem ---\n";

    cout << "1. Merge Sort: T(n) = 2T(n/2) + n\n";
    cout << "   a=2, b=2, f(n)=n; Case 2: O(n log n)\n\n";

    cout << "2. Balanced Quick Sort: T(n) = 2T(n/2) + n\n";
    cout << "   a=2, b=2, f(n)=n; Case 2: O(n log n)\n\n";

    cout << "3. Worst Quick Sort: T(n) = T(n-1) + n\n";
    cout << "   This is not a Master Theorem form.\n";
    cout << "   Expanding gives O(n^2).\n\n";

    cout << "Tail-recursion elimination replaces a recursive call\n";
    cout << "at the end of a function with a loop, reducing stack use.\n";

    return 0;
}
