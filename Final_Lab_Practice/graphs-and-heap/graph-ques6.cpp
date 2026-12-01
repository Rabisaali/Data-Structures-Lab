
#include<iostream>
using namespace std;

const int v=100;
int graph[v][v];

void prims(int n, int src) {
    bool done[v]={false};
    int parent[v];
    int dist[v];

    for(int i=0; i<n; i++) {
        dist[i]=99999;
        parent[i]=-1;
    }

    dist[src]=0;

    int total=0;
    int maxCost=0;
    int count=0;

    cout<<"Selected Fiber-Optic Connections:\n";
    cout<<"Connection    Installation Cost\n";

    for(int i=0; i<n; i++) {
        int u=-1;

        for(int j=0; j<n; j++) {
            if(!done[j] && (u==-1 || dist[j]<dist[u])) {
                u=j;
            }
        }

        if(u==-1 || dist[u]==99999)
            break;

        done[u]=true;

        if(parent[u]!=-1) {
            cout<<parent[u]<<" - "<<u<<"             "<<dist[u]<<"\n";

            total+=dist[u];
            count++;

            if(dist[u]>maxCost)
                maxCost=dist[u];
        }

        for(int j=0; j<n; j++) {
            if(!done[j] && graph[u][j]!=0 && graph[u][j]<dist[j]) {
                dist[j]=graph[u][j];
                parent[j]=u;
            }
        }
    }

    cout<<"\nTotal Connections Installed: "<<count;
    
    if(count!=n-1) {
        cout<<"\nNetwork cannot connect all buildings!";
        return;
    }

    cout<<"\nMinimum Installation Cost: "<<total<<" units";
    cout<<"\nMaximum Selected Connection Cost: "<<maxCost<<" units";
    cout<<"\nAll Buildings Successfully Connected!";
}

int main() {
    int n,e;
    cout<<"Buildings: ";
    cin>>n;

    cout<<"Possible Connections: ";
    cin>>e;

    // Initialize graph
    for(int i=0; i<n; i++) {
        for(int j=0; j<n; j++) {
            graph[i][j]=0;
        }
    }

    cout<<"Building1 Building2 Cost\n";

    for(int i=0; i<e; i++) {
        int a,b,c;
        cin>>a>>b>>c;

        graph[a][b]=c;
        graph[b][a]=c;
    }

    int src;
    cout<<"Central IT Department: ";
    cin>>src;

    prims(n,src);

    return 0;
}
