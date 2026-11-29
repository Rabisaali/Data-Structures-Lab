#include<iostream>
using namespace std;
int Radixsort(int n, int* arr, int mx) {
    int place=1;
    int pass=1;
    while(mx/place>0) {
        int bucket[10][n];
        int count[10]={};

        for(int i=0; i<n; i++) {
            int digit=(arr[i]/place)%10;

            bucket[digit][count[digit]]=arr[i];
            count[digit]++;
        }
        int idx=0;
        for(int i=0; i<10; i++) {
            for(int j=0; j<count[i]; j++) {
                arr[idx++]=bucket[i][j];
            }
        }
        cout << "Pass " << pass << ":\n";
        pass++;
        for(int i=0; i<n; i++) cout << arr[i] << " ";
        cout << endl;
        place*=10;
    }
    return pass;
}

int binarySearch(int* arr, int n, int key) {
    int l=0, r=n;
    while(l<r) {
        int mid=l+(r-l)/2;

        if(arr[mid]==key) return mid;

        else if (arr[mid]<key) {
            l=mid+1;
        }
        else r=mid;
    }

    return l;

}

int main () {
    int n;
    cout << "Number of Packages: ";
    cin >> n;
    int arr[n];

    int mx=0;
    cout << "Tracking IDs: ";
    for(int i=0; i<n; i++) {
        cin >> arr[i];
        if(arr[i]>mx) mx=arr[i];
    }
    int start, end;
    cout << "Tracking ID Range: ";
    cin >> start >> end;
   
    
    int p = Radixsort(n, arr, mx);
    cout << "Sorted Tracking IDs: ";
    for(int i=0; i<n; i++) cout << arr[i] << " ";
    int ans=binarySearch(arr, n, end)-binarySearch(arr, n, start);
    cout << "\nPackages within Range:\n";

    for(int i=binarySearch(arr, n, start); i<binarySearch(arr, n, end); i++) cout << arr[i] << " ";
    cout << "Total Matching Packages: " << ans << "\n";
    cout << "Total Radix Sort Passes: " << p << "\n";
}