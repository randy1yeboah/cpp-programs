#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>

using namespace std;

// Function to generate random numbers
void generateRandomNumbers(vector<int>& arr, int size, int range) {
    srand(time(0));
    for (int i = 0; i < size; i++) {
        arr.push_back(rand() % range);
    }
}

// Selection Sort Algorithm
void selectionSort(vector<int>& arr) {
    int n = arr.size();
    for (int i = 0; i < n - 1; i++) {
        int minIndex = i;
        for (int j = i + 1; j < n; j++) {
            if (arr[j] < arr[minIndex]) {
                minIndex = j;
            }
        }
        swap(arr[minIndex], arr[i]);
    }
}

// Merge function for Merge Sort
void merge(vector<int>& arr, int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;
    vector<int> leftArr(n1), rightArr(n2);

    for (int i = 0; i < n1; i++) leftArr[i] = arr[left + i];
    for (int i = 0; i < n2; i++) rightArr[i] = arr[mid + 1 + i];

    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        if (leftArr[i] <= rightArr[j]) {
            arr[k] = leftArr[i++];
        } else {
            arr[k] = rightArr[j++];
        }
        k++;
    }
    while (i < n1) arr[k++] = leftArr[i++];
    while (j < n2) arr[k++] = rightArr[j++];
}

// Merge Sort Algorithm
void mergeSort(vector<int>& arr, int left, int right) {
    if (left < right) {
        int mid = left + (right - left) / 2;
        mergeSort(arr, left, mid);
        mergeSort(arr, mid + 1, right);
        merge(arr, left, mid, right);
    }
}

// Recursive Binary Search Algorithm
int binarySearch(const vector<int>& arr, int left, int right, int target, int& loopCount) {
    loopCount++;
    if (left <= right) {
        int mid = left + (right - left) / 2;
        if (arr[mid] == target) return mid;
        if (arr[mid] > target) return binarySearch(arr, left, mid - 1, target, loopCount);
        return binarySearch(arr, mid + 1, right, target, loopCount);
    }
    return -1;
}

int main() {
    vector<int> numbers;
    int size = 1000;
    int range = 10000;

    // Generate random numbers
    generateRandomNumbers(numbers, size, range);

    // Copy array for a second sort
    vector<int> numbersCopy = numbers;

    // Sort using Selection Sort
    selectionSort(numbers);
    cout << "Selection Sort completed.\n";

    // Sort using Merge Sort
    mergeSort(numbersCopy, 0, size - 1);
    cout << "Merge Sort completed.\n";

    // Choose a random target from the sorted list
    srand(time(0));
    int target = numbers[rand() % size];

    // Perform Recursive Binary Search
    int loopCount = 0;
    int result = binarySearch(numbers, 0, size - 1, target, loopCount);

    // Display search result
    if (result != -1) {
        cout << "Element " << target << " found at index " << result << " in " << loopCount << " recursive calls.\n";
    } else {
        cout << "Element " << target << " not found after " << loopCount << " recursive calls.\n";
    }

    return 0;
}
