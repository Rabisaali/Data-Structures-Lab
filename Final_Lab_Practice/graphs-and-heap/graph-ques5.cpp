
#include<iostream>
using namespace std;

const int INF=999999;

int graph[100][100];
int weight[100][100];

int mindistance(bool done[], int dist[], int v) {
    int min=INF;
    int index=-1;

    for(int i=0; i<v; i++) {
        if(!done[i] && dist[i]<min) {
            min=dist[i];
            index=i;
        }
    }

    return index;
}

void dijkstra(int src, int dest, int truck, int v) {
    bool done[100]={false};
    int dist[100];
    int parent[100];

    for(int i=0; i<v; i++) {
        dist[i]=INF;
        parent[i]=-1;
    }

    dist[src]=0;

    // Display excluded roads
    cout<<"\nExcluded Roads:\n";

    for(int i=0; i<v; i++) {
        for(int j=i+1; j<v; j++) {
            if(weight[i][j]!=0 && weight[i][j]<truck) {
                cout<<i<<" - "<<j
                    <<" (Weight Limit: "<<weight[i][j]
                    <<" tons)\n";
            }
        }
    }

    // Dijkstra Algorithm
    for(int i=0; i<v; i++) {
        int u=mindistance(done,dist,v);

        if(u==-1)
            break;

        done[u]=true;

        for(int V=0; V<v; V++) {

            // Check if road exists and is eligible
            if(!done[V] &&
               graph[u][V]!=0 &&
               weight[u][V]>=truck &&
               dist[u]!=INF &&
               dist[u]+graph[u][V]<dist[V]) {

                dist[V]=dist[u]+graph[u][V];
                parent[V]=u;
            }
        }
    }

    // Check whether destination is reachable
    if(dist[dest]==INF) {
        cout<<"\nNo Safe Transportation Route Exists\n";
        return;
    }

    // Reconstruct route
    int path[100];
    int count=0;

    int curr=dest;

    while(curr!=-1) {
        path[count]=curr;
        count++;
        curr=parent[curr];
    }

    cout<<"\nFastest Valid Route: ";

    for(int i=count-1; i>=0; i--) {
        cout<<path[i];

        if(i!=0)
            cout<<" -> ";
    }

    cout<<"\nMinimum Travel Time: "
        <<dist[dest]<<" hours\n";

    cout<<"Transportation Route Available\n";
}

int main() {
    int v,e;

    cout<<"Cities: ";
    cin>>v;

    cout<<"Roads: ";
    cin>>e;

    // Initialize matrices
    for(int i=0; i<v; i++) {
        for(int j=0; j<v; j++) {
            graph[i][j]=0;
            weight[i][j]=0;
        }
    }

    cout<<"Source Destination Time WeightLimit\n";

    for(int i=0; i<e; i++) {
        int s,d,t,w;
        cin>>s>>d>>t>>w;

        // Bidirectional roads
        graph[s][d]=t;
        graph[d][s]=t;

        weight[s][d]=w;
        weight[d][s]=w;
    }

    int src,dest,truck;

    cout<<"Starting City: ";
    cin>>src;

    cout<<"Destination City: ";
    cin>>dest;

    cout<<"Truck Weight: ";
    cin>>truck;

    dijkstra(src,dest,truck,v);

    return 0;
}
