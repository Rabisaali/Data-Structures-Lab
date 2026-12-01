
#include<iostream>
using namespace std;

const int N=8;

char board[N][N];
int count=0;

bool isSafe(int row, int col, int n) {

    // Check same column (above current row)
    for(int i=0; i<row; i++) {
        if(board[i][col]=='T')
            return false;
    }

    // Check upper-left diagonal
    int i=row-1;
    int j=col-1;

    while(i>=0 && j>=0) {
        if(board[i][j]=='T')
            return false;

        i--;
        j--;
    }

    // Check upper-right diagonal
    i=row-1;
    j=col+1;

    while(i>=0 && j<n) {
        if(board[i][j]=='T')
            return false;

        i--;
        j++;
    }

    return true;
}

void solve(int row, int n) {

    // All N towers placed
    if(row==n) {
        count++;

        cout<<"Arrangement "<<count<<":\n";

        for(int i=0; i<n; i++) {
            for(int j=0; j<n; j++) {
                cout<<board[i][j]<<" ";
            }
            cout<<"\n";
        }

        cout<<"\n";
        return;
    }

    // Try placing tower in every column
    for(int col=0; col<n; col++) {

        if(isSafe(row,col,n)) {

            board[row][col]='T';

            solve(row+1,n);

            // Backtracking
            board[row][col]='.';
        }
    }
}

int main() {

    int n;
    cin>>n;

    // Initialize board
    for(int i=0; i<n; i++) {
        for(int j=0; j<n; j++) {
            board[i][j]='.';
        }
    }

    solve(0,n);

    if(count==0) {
        cout<<"No valid arrangement exists!";
    }
    else {
        cout<<"Total Valid Arrangements: "<<count;
    }

    return 0;
}
