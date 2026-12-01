
#include<iostream>
#include<iomanip>
using namespace std;

const int EMPTY=-1;

int h1(int key, int m) {
    return key%m;
}

int h2(int key, int m) {
    return 1+(key%(m-1));
}

int doubleHash(int key, int i, int m) {
    return (h1(key,m)+i*h2(key,m))%m;
}

int linearHash(int key, int i, int m) {
    return (h1(key,m)+i)%m;
}

void fill(int arr[], int m) {
    for(int i=0; i<m; i++)
        arr[i]=EMPTY;
}

int insertDouble(int arr[], int key, int m, int &probes) {
    int first=h1(key,m);
    int second=h2(key,m);

    cout<<key<<"   "<<first<<"   "<<second<<"   ";

    cout<<"Probing Sequence: ";

    for(int i=0; i<m; i++) {
        int idx=doubleHash(key,i,m);

        if(i>0)
            cout<<" -> ";

        cout<<idx;
        probes++;

        if(arr[idx]==EMPTY) {
            arr[idx]=key;
            cout<<"   Final Index: "<<idx;
            cout<<"   Probes: "<<i+1<<"\n";
            return idx;
        }
    }

    cout<<"   Table Full\n";
    return -1;
}

int insertLinear(int arr[], int key, int m) {
    int probes=0;

    for(int i=0; i<m; i++) {
        int idx=linearHash(key,i,m);
        probes++;

        if(arr[idx]==EMPTY) {
            arr[idx]=key;
            return probes;
        }
    }

    return probes;
}

void print(int arr[], int m) {
    for(int i=0; i<m; i++) {
        cout<<i<<": ";

        if(arr[i]==EMPTY)
            cout<<"EMPTY";
        else
            cout<<arr[i];

        cout<<"\n";
    }
}

void searchDouble(int arr[], int key, int m) {
    cout<<"\nSearch Token "<<key<<":\n";
    cout<<"Probing Sequence: ";

    int probes=0;

    for(int i=0; i<m; i++) {
        int idx=doubleHash(key,i,m);

        if(i>0)
            cout<<" -> ";

        cout<<idx;
        probes++;

        if(arr[idx]==EMPTY) {
            cout<<"\nToken Not Found\n";
            cout<<"Total Probes: "<<probes<<"\n";
            return;
        }

        if(arr[idx]==key) {
            cout<<"\nToken Found at Index "<<idx<<"\n";
            cout<<"Total Probes: "<<probes<<"\n";
            return;
        }
    }

    cout<<"\nToken Not Found\n";
    cout<<"Total Probes: "<<probes<<"\n";
}

int main() {
    int m,n;

    cout<<"Hash Table Size: ";
    cin>>m;

    cout<<"Number of Access Tokens: ";
    cin>>n;

    int* tokens=new int[n];
    int* doubleTable=new int[m];
    int* linearTable=new int[m];

    fill(doubleTable,m);
    fill(linearTable,m);

    cout<<"Access Tokens:\n";

    for(int i=0; i<n; i++)
        cin>>tokens[i];

    int totalDouble=0;
    int totalLinear=0;

    cout<<"\nDouble Hashing:\n";
    cout<<"Token   H1   H2   Probing Sequence   Final Index   Probes\n";

    for(int i=0; i<n; i++) {
        int probes=0;

        insertDouble(doubleTable,tokens[i],m,probes);
        totalDouble+=probes;
    }

    cout<<"\nDouble Hashing Table:\n";
    print(doubleTable,m);

    for(int i=0; i<n; i++) {
        totalLinear+=insertLinear(linearTable,tokens[i],m);
    }

    cout<<"\nPerformance Comparison:\n";

    cout<<"Linear Probing:\n";
    cout<<"Total Probes: "<<totalLinear<<"\n";
    cout<<"Average Probes: "
        <<fixed<<setprecision(2)
        <<(double)totalLinear/n<<"\n";

    cout<<"Double Hashing:\n";
    cout<<"Total Probes: "<<totalDouble<<"\n";
    cout<<"Average Probes: "
        <<(double)totalDouble/n<<"\n";

    cout<<"Better Technique for Given Dataset:\n";

    if(totalDouble<totalLinear)
        cout<<"Double Hashing\n";
    else if(totalLinear<totalDouble)
        cout<<"Linear Probing\n";
    else
        cout<<"Both Techniques Performed Equally\n";

    int key;

    cout<<"\nSearch Token: ";
    cin>>key;

    searchDouble(doubleTable,key,m);

    delete[] tokens;
    delete[] doubleTable;
    delete[] linearTable;

    return 0;
}
