
#include<iostream>
using namespace std;

const int N=6;

int maze[N][N];
bool visited[N][N]={false};
int count=0;

void solve(int r, int c, string path) {

    // Destination reached
    if(r==N-1 && c==N-1) {
        count++;
        cout<<"Path "<<count<<": "<<path<<"\n";
        return;
    }

    visited[r][c]=true;

    // Up
    if(r-1>=0 && maze[r-1][c]==1 && !visited[r-1][c]) {
        solve(r-1,c,path+"U");
    }

    // Down
    if(r+1<N && maze[r+1][c]==1 && !visited[r+1][c]) {
        solve(r+1,c,path+"D");
    }

    // Left
    if(c-1>=0 && maze[r][c-1]==1 && !visited[r][c-1]) {
        solve(r,c-1,path+"L");
    }

    // Right
    if(c+1<N && maze[r][c+1]==1 && !visited[r][c+1]) {
        solve(r,c+1,path+"R");
    }

    // Backtracking
    visited[r][c]=false;
}

int main() {
    int n;
    cin>>n;

    for(int i=0; i<n; i++) {
        for(int j=0; j<n; j++) {
            cin>>maze[i][j];
        }
    }

    // Blocked starting or destination cell
    if(maze[0][0]==0 || maze[n-1][n-1]==0) {
        cout<<"No safe path exists!";
        return 0;
    }

    solve(0,0,"");

    if(count==0)
        cout<<"No safe path exists!";
    else
        cout<<"Total Valid Paths: "<<count;

    return 0;
}
