
#include<iostream>
#include<iomanip>
using namespace std;

long long inversions = 0;

void display(int arr[], int low, int high) {
    for(int i=low; i<=high; i++) {
        cout << arr[i] << " ";
    }
    cout << endl;
}

void merge(int* arr, int low, int mid, int high) {

    int n1 = mid-low+1;
    int n2 = high-mid;

    int L1[n1], L2[n2];

    for(int i=0; i<n1; i++)
        L1[i] = arr[low+i];

    for(int i=0; i<n2; i++)
        L2[i] = arr[mid+1+i];

    int i=0, j=0, k=low;

    while(i<n1 && j<n2) {

        if(L1[i] <= L2[j]) {
            arr[k++] = L1[i++];
        }

        else {
            arr[k++] = L2[j++];

            // All remaining elements in L1
            // form inversions with L2[j-1]
            inversions += (n1-i);
        }
    }

    while(i<n1) {
        arr[k++] = L1[i++];
    }

    while(j<n2) {
        arr[k++] = L2[j++];
    }

    // Display merged subarray
    display(arr, low, high);
}

void mergesort(int* arr, int low, int high) {

    if(low < high) {

        int mid = (low+high)/2;

        mergesort(arr, low, mid);
        mergesort(arr, mid+1, high);

        merge(arr, low, mid, high);
    }
}

int main() {

    int n;

    cout << "Number of Production Orders: ";
    cin >> n;

    int arr[1000];

    cout << "Production Priorities:" << endl;

    for(int i=0; i<n; i++) {
        cin >> arr[i];
    }

    cout << "\nMerged Subarrays:" << endl;

    // Merge Sort + Inversion Counting
    inversions = 0;

    mergesort(arr, 0, n-1);

    cout << "\nCorrected Production Sequence:" << endl;
    display(arr, 0, n-1);

    // Maximum possible inversions
    long long maximum = (1LL*n*(n-1))/2;

    // Disorder percentage
    double disorder = (inversions*100.0)/maximum;

    cout << "Total Inversions: " << inversions << endl;

    cout << "Maximum Possible Inversions: "
         << maximum << endl;

    cout << fixed << setprecision(2);

    cout << "Production Disorder: "
         << disorder << "%" << endl;

    cout << "Classification:" << endl;

    if(disorder == 0) {
        cout << "Fully Organized";
    }

    else if(disorder <= 25) {
        cout << "Slightly Disorganized";
    }

    else if(disorder <= 50) {
        cout << "Moderately Disorganized";
    }

    else {
        cout << "Highly Disorganized";
    }

    return 0;
}
