
#include<iostream>
using namespace std;

string s;
string part[12];
int count=0;

// Check whether substring is palindrome
bool isPalindrome(int start, int end) {

    while(start<end) {
        if(s[start]!=s[end])
            return false;

        start++;
        end--;
    }

    return true;
}

void solve(int start, int size) {

    // Entire string partitioned
    if(start==s.length()) {

        count++;

        cout<<"Partition "<<count<<": ";

        for(int i=0; i<size; i++) {
            cout<<part[i];

            if(i<size-1)
                cout<<" | ";
        }

        cout<<"\n";
        return;
    }

    // Try all possible substrings
    for(int end=start; end<s.length(); end++) {

        if(isPalindrome(start,end)) {

            // Include palindrome substring
            part[size]=s.substr(start,end-start+1);

            solve(end+1,size+1);

            // Backtracking is automatic here
            // because part[size] gets overwritten
        }
    }
}

int main() {

    cout<<"DNA Sequence: ";
    cin>>s;

    solve(0,0);

    if(count==0)
        cout<<"No valid partition exists!";
    else
        cout<<"Total Valid Partitions: "<<count;

    return 0;
}
