
#include <iostream>
#include <iomanip>
using namespace std;

void display(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        cout << arr[i] << " ";
    }
    cout << endl;
}

// Three-Way Partitioning
void quickSort(int arr[], int low, int high) {

    if (low >= high) {
        return;
    }

    int pivot = arr[low];

    int lt = low;
    int i = low + 1;
    int gt = high;

    while (i <= gt) {

        if (arr[i] < pivot) {
            swap(arr[lt], arr[i]);

            lt++;
            i++;
        }

        else if (arr[i] > pivot) {
            swap(arr[i], arr[gt]);

            gt--;
        }

        else {
            i++;
        }
    }

    // Recursively sort only smaller and greater partitions

    quickSort(arr, low, lt - 1);

    quickSort(arr, gt + 1, high);
}

int main() {

    int n;
    int arr[1000];

    cout << "Number of Ratings: ";
    cin >> n;

    cout << "Customer Ratings:" << endl;

    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }

    // Part A: Three-Way Quick Sort

    quickSort(arr, 0, n - 1);

    cout << "\nSorted Ratings:" << endl;
    display(arr, n);

    // Part B: Calculate frequencies

    int freq[6] = {0};

    for (int i = 0; i < n; i++) {
        freq[arr[i]]++;
    }

    cout << "\nRating Frequencies:" << endl;

    int maxFreq = 0;
    int mostFrequent = 0;

    for (int i = 1; i <= 5; i++) {

        cout << "Rating " << i << ": " << freq[i] << endl;

        if (freq[i] >= maxFreq) {
            maxFreq = freq[i];
            mostFrequent = i;
        }
    }

    cout << "Most Frequent Rating: " << mostFrequent << endl;
    cout << "Frequency: " << maxFreq << endl;

    // Calculate Median

    double median;

    if (n % 2 == 1) {
        median = arr[n / 2];
    }
    else {
        median = (arr[n / 2 - 1] + arr[n / 2]) / 2.0;
    }

    cout << fixed << setprecision(1);
    cout << "Median Rating: " << median << endl;

    // Calculate satisfied customers (ratings 4 and 5)

    int satisfied = 0;

    for (int i = 4; i <= 5; i++) {
        satisfied += freq[i];
    }

    double percentage = (satisfied * 100.0) / n;

    cout << "Satisfied Customers: " << satisfied << endl;

    cout << fixed << setprecision(2);
    cout << "Customer Satisfaction Percentage: "
         << percentage << "%" << endl;

    // Calculate dissatisfied customers (ratings 1 and 2)

    int dissatisfied = freq[1] + freq[2];

    cout << "Dissatisfied Customers: " << dissatisfied << endl;

    return 0;
}
