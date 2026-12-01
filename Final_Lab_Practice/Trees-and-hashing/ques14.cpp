
#include<iostream>
using namespace std;

enum state {DELETED, EMPTY, OCCUPIED};

int m;
int* arr;
state* s;
int count=0;

void fill() {
    for(int i=0; i<m; i++) {
        s[i]=EMPTY;
    }
}

int fun(int key, int i) {
    return (key+i)%m;
}

int insert(int k) {
    int deleted=-1;

    for(int i=0; i<m; i++) {
        int idx=fun(k,i);

        if(s[idx]==OCCUPIED) {
            if(arr[idx]==k) {
                cout<<"Duplicate employee ID\n";
                return -1;
            }
            count++;
        }
        else if(s[idx]==DELETED) {
            if(deleted==-1)
                deleted=idx;
        }
        else if(s[idx]==EMPTY) {
            if(deleted!=-1)
                idx=deleted;

            arr[idx]=k;
            s[idx]=OCCUPIED;
            return idx;
        }
    }

    if(deleted!=-1) {
        arr[deleted]=k;
        s[deleted]=OCCUPIED;
        return deleted;
    }

    cout<<"Cannot insert. Hash table is full\n";
    return -1;
}

void Delete(int k) {
    for(int i=0; i<m; i++) {
        int idx=fun(k,i);

        if(s[idx]==EMPTY)
            break;

        if(s[idx]==OCCUPIED && arr[idx]==k) {
            s[idx]=DELETED;
            cout<<"Employee "<<k<<" Deleted\n";
            return;
        }
    }

    cout<<"Employee not found\n";
}

void search(int k) {
    cout<<"\nSearch for Employee "<<k<<":\n";
    cout<<"Probing Sequence: ";

    int probe=0;

    for(int i=0; i<m; i++) {
        int idx=fun(k,i);

        if(i>0)
            cout<<" -> ";

        cout<<idx;
        probe++;

        if(s[idx]==OCCUPIED && arr[idx]==k) {
            cout<<"\nEmployee Found at Index "<<idx<<"\n";
            cout<<"Total Probes: "<<probe<<"\n";
            return;
        }

        if(s[idx]==EMPTY)
            break;
    }

    cout<<"\nEmployee Not Found\n";
    cout<<"Total Probes: "<<probe<<"\n";
}

void print() {
    for(int i=0; i<m; i++) {
        cout<<i<<": ";

        if(s[i]==EMPTY)
            cout<<"EMPTY";
        else if(s[i]==DELETED)
            cout<<"DELETED";
        else
            cout<<arr[i];

        cout<<"\n";
    }
}

int main() {
    cout<<"Hash Table Size: ";
    cin>>m;

    arr=new int[m];
    s=new state[m];

    fill();

    int n,v;

    cout<<"Number of Employees: ";
    cin>>n;

    cout<<"Employee IDs:\n";

    for(int i=0; i<n; i++) {
        cin>>v;
        int idx=insert(v);
    }

    cout<<"\nInitial Hash Table:\n";
    print();

    cout<<"Total Insertion Collisions: "<<count<<"\n";

    int d;
    cout<<"Delete Employee: ";
    cin>>d;

    Delete(d);

    int se;
    cout<<"Search Employee: ";
    cin>>se;

    search(se);

    int ne;
    cout<<"New Employee: ";
    cin>>ne;

    int idx=insert(ne);

    if(idx!=-1)
        cout<<"Employee "<<ne<<" Inserted at Index "<<idx<<"\n";

    cout<<"\nUpdated Hash Table:\n";
    print();

    delete[] arr;
    delete[] s;

    return 0;
}
