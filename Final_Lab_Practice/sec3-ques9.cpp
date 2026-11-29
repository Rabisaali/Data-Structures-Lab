
#include<iostream>
using namespace std;

struct Sales {
    int productID;
    int quantity;
};

// Display sales records
void display(Sales arr[], int n) {

    for(int i=0; i<n; i++) {
        cout << arr[i].productID << " "
             << arr[i].quantity << endl;
    }
}

// Part A: Merge Sort merge function
void merge(Sales arr[], int low, int mid, int high) {

    int n1 = mid-low+1;
    int n2 = high-mid;

    Sales L1[n1], L2[n2];

    for(int i=0; i<n1; i++)
        L1[i] = arr[low+i];

    for(int i=0; i<n2; i++)
        L2[i] = arr[mid+1+i];

    int i=0, j=0, k=low;

    while(i<n1 && j<n2) {

        if(L1[i].productID <= L2[j].productID) {
            arr[k++] = L1[i++];
        }
        else {
            arr[k++] = L2[j++];
        }
    }

    while(i<n1)
        arr[k++] = L1[i++];

    while(j<n2)
        arr[k++] = L2[j++];
}

// Part A: Merge Sort
void mergeSort(Sales arr[], int low, int high) {

    if(low < high) {

        int mid = low+(high-low)/2;

        mergeSort(arr, low, mid);
        mergeSort(arr, mid+1, high);

        merge(arr, low, mid, high);
    }
}

// Part B: Merge two sorted branch reports
// Also combine identical product IDs

int combine(Sales A[], int n1, Sales B[], int n2, Sales result[]) {

    int i=0, j=0, k=0;

    while(i<n1 && j<n2) {

        if(A[i].productID < B[j].productID) {

            result[k++] = A[i++];
        }

        else if(A[i].productID > B[j].productID) {

            result[k++] = B[j++];
        }

        else {

            // Same product ID: Add quantities

            result[k].productID = A[i].productID;

            result[k].quantity =
                A[i].quantity + B[j].quantity;

            k++;
            i++;
            j++;
        }
    }

    // Copy remaining records

    while(i<n1) {
        result[k++] = A[i++];
    }

    while(j<n2) {
        result[k++] = B[j++];
    }

    return k;
}

int main() {

    int K;

    cout << "Number of Branches: ";
    cin >> K;

    Sales branch[10][100];
    int sizes[10];

    // Part A: Input and sort each branch

    for(int b=0; b<K; b++) {

        cout << "\nBranch " << b+1 << ":" << endl;

        cin >> sizes[b];

        for(int i=0; i<sizes[b]; i++) {

            cin >> branch[b][i].productID
                >> branch[b][i].quantity;
        }

        mergeSort(branch[b], 0, sizes[b]-1);

        cout << "\nSorted Branch " << b+1 << ":" << endl;

        display(branch[b], sizes[b]);
    }

    // Part B: Consolidate branch reports

    Sales result[1000];
    Sales temp[1000];

    // Start with the first branch report

    int currentSize = sizes[0];

    for(int i=0; i<currentSize; i++) {
        result[i] = branch[0][i];
    }

    // Repeatedly merge the next branch report

    for(int b=1; b<K; b++) {

        int newSize = combine(
            result, currentSize,
            branch[b], sizes[b],
            temp
        );

        currentSize = newSize;

        for(int i=0; i<currentSize; i++) {
            result[i] = temp[i];
        }
    }

    // Display consolidated report

    cout << "\nConsolidated Sales Report:" << endl;

    cout << "Product ID Total Quantity" << endl;

    int totalQuantity = 0;
    int maxQuantity = -1;
    int bestProduct = -1;

    for(int i=0; i<currentSize; i++) {

        cout << result[i].productID << " "
             << result[i].quantity << endl;

        totalQuantity += result[i].quantity;

        if(result[i].quantity > maxQuantity) {

            maxQuantity = result[i].quantity;
            bestProduct = result[i].productID;
        }
    }

    cout << "Total Distinct Products: "
         << currentSize << endl;

    cout << "Total Quantity Sold: "
         << totalQuantity << endl;

    cout << "Best-Selling Product: "
         << bestProduct << endl;

    cout << "Quantity Sold: "
         << maxQuantity << endl;

    return 0;
}
