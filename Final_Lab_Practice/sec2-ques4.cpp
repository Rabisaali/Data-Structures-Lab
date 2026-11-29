
#include <iostream>
using namespace std;

int comparisons = 0;
int partitions = 0;

void display(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        cout << arr[i] << " ";
    }
    cout << endl;
}

int partition(int arr[], int low, int high, int n, bool show) {

    int pivot = arr[high];
    int i = low - 1;

    for (int j = low; j < high; j++) {

        comparisons++;

        if (arr[j] <= pivot) {
            i++;

            int temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
        }
    }

    int temp = arr[i + 1];
    arr[i + 1] = arr[high];
    arr[high] = temp;

    int pivotIndex = i + 1;

    partitions++;

    if (show) {
        cout << "Partition " << partitions << ":" << endl;
        cout << "Pivot: " << pivot << endl;
        cout << "Pivot Index: " << pivotIndex << endl;
        cout << "Array: ";
        display(arr, n);
    }

    return pivotIndex;
}

void quickSort(int arr[], int low, int high, int n, bool show) {

    if (low < high) {

        int pivotIndex = partition(arr, low, high, n, show);

        quickSort(arr, low, pivotIndex - 1, n, show);
        quickSort(arr, pivotIndex + 1, high, n, show);
    }
}

int main() {

    int n;

    cout << "Number of Containers: ";
    cin >> n;

    int arr[100];
    int sorted[100];

    cout << "Container Weights:" << endl;

    for (int i = 0; i < n; i++) {
        cin >> arr[i];
        sorted[i] = arr[i];
    }

    // Part A: Quick Sort with partition display

    partitions = 0;
    comparisons = 0;

    quickSort(arr, 0, n - 1, n, true);

    cout << "\nFinal Sorted Array:" << endl;
    display(arr, n);

    // Part B: Performance of original array

    int originalComparisons = comparisons;
    int originalPartitions = partitions;

    // Part B: Sort an already sorted array

    comparisons = 0;
    partitions = 0;

    quickSort(arr, 0, n - 1, n, false);

    int sortedComparisons = comparisons;
    int sortedPartitions = partitions;

    cout << "\nPerformance Comparison:" << endl;

    cout << "Original Unsorted Array:" << endl;
    cout << "Total Comparisons: " << originalComparisons << endl;
    cout << "Total Partitions: " << originalPartitions << endl;

    cout << "\nAlready Sorted Array:" << endl;
    cout << "Total Comparisons: " << sortedComparisons << endl;
    cout << "Total Partitions: " << sortedPartitions << endl;

    cout << "\nBetter Input Arrangement:" << endl;

    if (originalComparisons < sortedComparisons) {
        cout << "Original Unsorted Array";
    }
    else if (sortedComparisons < originalComparisons) {
        cout << "Already Sorted Array";
    }
    else {
        cout << "Both Arrangements Required Equal Comparisons";
    }

    return 0;
}
