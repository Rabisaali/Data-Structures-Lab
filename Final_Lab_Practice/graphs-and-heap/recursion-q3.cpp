
#include<iostream>
using namespace std;

int arr[15];
int chosen[15];
int count=0;

void solve(int i, int n, int sum, int target, int size) {

    // Target reached
    if(sum==target) {
        count++;

        cout<<"Combination "<<count<<": ";

        for(int j=0; j<size; j++) {
            cout<<chosen[j]<<" ";
        }

        cout<<"\n";
        return;
    }

    // Out of bounds or sum exceeds target
    if(i==n || sum>target)
        return;

    // Include current voucher
    chosen[size]=arr[i];
    solve(i+1,n,sum+arr[i],target,size+1);

    // Exclude current voucher
    solve(i+1,n,sum,target,size);
}

int main() {

    int n,target;

    cout<<"Number of Vouchers: ";
    cin>>n;

    cout<<"Voucher Values: ";
    for(int i=0; i<n; i++)
        cin>>arr[i];

    cout<<"Target Amount: ";
    cin>>target;

    solve(0,n,0,target,0);

    if(count==0)
        cout<<"No valid combination exists!";
    else
        cout<<"Total Valid Combinations: "<<count;

    return 0;
}
