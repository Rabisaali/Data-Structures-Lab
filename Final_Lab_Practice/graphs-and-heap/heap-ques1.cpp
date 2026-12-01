#include<iostream>

using namespace std;

int parent(int i) {return (i-1)/2;}
int left(int i) {return 2*i+1;}
int right(int i) {return 2*i+2;}

void heapifyUp(int heap[], int i) {
    while(i>0 && heap[parent(i)]>heap[i]) {
        swap(heap[parent(i)], heap[i]);
        i=parent(i);
    }
}

void heapifyDown(int heap[], int i, int n) {
    while(true) {
        int smallest=i;
        int l=left(i);
        int r=right(i);

        if (l<n && heap[i]>heap[l]) smallest=l;
        if (r<n && heap[smallest]>heap[r]) smallest=r;

        if (smallest==i) return;
        else {
            swap(heap[smallest], heap[i]);
            i=smallest;
        }
    }
    
}

void displayDescending(int heap[], int size) {
    int temp[1000];
    int sorted[1000];

    for(int i=0; i<size; i++)
        temp[i]=heap[i];

    int n=size;

    for(int i=0; i<size; i++) {
        sorted[i]=temp[0];

        temp[0]=temp[n-1];
        n--;

        if(n>0)
            heapifyDown(temp,0,n);
    }

    for(int i=size-1; i>=0; i--)
        cout<<sorted[i]<<" ";

    cout<<"\n";
}

void insert(int heap[], int &size, int k, int v) {
    if(size<k) {
        heap[size]=v;
        heapifyUp(heap,size);
        size++;
    }
    else if(v>heap[0]) {
        heap[0]=v;
        heapifyDown(heap,0,size);
    }
}


int main() {
    int heap[1000];
    int size=0;

    int n,k,v;

    cout<<"Initial Students: ";
    cin>>n;

    cout<<"Scores:\n";

    int scores[1000];

    for(int i=0; i<n; i++)
        cin>>scores[i];

    cout<<"Available Scholarships: ";
    cin>>k;

    // Part A: Initial Shortlisting
    for(int i=0; i<n; i++) {
        insert(heap,size,k,scores[i]);
    }

    cout<<"\nInitial Shortlisted Scores: ";
    displayDescending(heap,size);

    int initialCutoff=heap[0];

    cout<<"Initial Scholarship Cutoff: "
        <<initialCutoff<<"\n";

    // Part B: Dynamic Ranking
    int m;

    cout<<"\nAdditional Students: ";
    cin>>m;

    cout<<"New Scores:\n";

    for(int i=0; i<m; i++) {
        cin>>v;
        insert(heap,size,k,v);
    }

    cout<<"\nFinal Shortlisted Scores: ";
    displayDescending(heap,size);

    int finalCutoff=heap[0];

    cout<<"Final Scholarship Cutoff: "
        <<finalCutoff<<"\n";

    cout<<"Increase in Cutoff Score: "
        <<finalCutoff-initialCutoff<<"\n";

    return 0;
}
