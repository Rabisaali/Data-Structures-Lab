
#include<iostream>
using namespace std;

struct e {
    int u, v, w;
};

int E, v;
e graph[1000];
int parent[100];

void sort() {
    for(int i=0; i<E-1; i++) {
        for(int j=0; j<E-i-1; j++) {
            if(graph[j].w>graph[j+1].w)
                swap(graph[j], graph[j+1]);
        }
    }
}

int findset(int x) {
    while(x!=parent[x])
        x=parent[x];

    return x;
}

void kruskal() {
    int original=0;

    for(int i=0; i<E; i++)
        original+=graph[i].w;

    cout<<"Original Annual Maintenance Cost: "<<original<<" units\n";

    sort();

    for(int i=0; i<v; i++)
        parent[i]=i;

    int tot=0, count=0, removed=0;

    cout<<"\nConnections to Retain:\n";

    for(int i=0; i<E; i++) {
        int a=findset(graph[i].u);
        int b=findset(graph[i].v);

        if(a!=b && count<v-1) {
            cout<<graph[i].u<<" - "<<graph[i].v
                <<" (Cost: "<<graph[i].w<<")\n";

            count++;
            tot+=graph[i].w;

            parent[a]=b;
        }
    }

    cout<<"\nConnections to Remove:\n";

    for(int i=0; i<E; i++) {
        int a=findset(graph[i].u);
        int b=findset(graph[i].v);

        // Edges not selected for MST are redundant
        if(a==b) {
            cout<<graph[i].u<<" - "<<graph[i].v
                <<" (Cost: "<<graph[i].w<<")\n";

            removed++;
        }
    }

    cout<<"\nTotal Retained Connections: "<<count;
    cout<<"\nTotal Removed Connections: "<<removed;

    if(count!=v-1) {
        cout<<"\nCannot connect all signal towers!";
        return;
    }

    cout<<"\nOptimized Annual Maintenance Cost: "<<tot<<" units";
    cout<<"\nTotal Annual Savings: "<<original-tot<<" units";
    cout<<"\nAll Signal Towers Remain Connected!";
}

int main() {
    cout<<"Signal Towers: ";
    cin>>v;

    cout<<"Communication Links: ";
    cin>>E;

    cout<<"Tower1 Tower2 MaintenanceCost\n";

    for(int i=0; i<E; i++) {
        cin>>graph[i].u>>graph[i].v>>graph[i].w;
    }

    kruskal();

    return 0;
}
