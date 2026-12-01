
#include<iostream>
#include<climits>
using namespace std;

class Node {
    public:
        int key;
        Node* left;
        Node* right;

        Node(int k) {
            key=k;
            left=NULL;
            right=NULL;
        }
};

Node* insert(Node* tree, int v) {
    if(tree==NULL) return new Node(v);
    else if (tree->key<v) {
        tree->right=insert(tree->right, v);
    }
    else if (tree->key>v) {
        tree->left=insert(tree->left, v);
    }
    return tree;
}

bool search(Node* tree, int v) {
    if(tree==NULL) return false;

    if(tree->key==v) return true;
    else if(v<tree->key) {
        return search(tree->left, v);
    }
    else {
        return search(tree->right, v);
    }
}

void inorder(Node* tree) {
    if(tree==NULL) return;

    inorder(tree->left);
    cout << tree->key << " ";
    inorder(tree->right);
}

void cheapest(Node* tree) {
    if(tree==NULL) return;

    Node* curr=tree;

    while(curr->left) {
        curr=curr->left;
    }

    cout << "Cheapest Property: " << curr->key << "\n";
}

void expensive(Node* tree) {
    if(tree==NULL) return;

    Node* curr=tree;

    while(curr->right) {
        curr=curr->right;
    }

    cout << "Most Expensive Property: " << curr->key << "\n";
}

void property(Node* tree, int budget) {

    Node* curr=tree;

    Node* floor=NULL;
    Node* ceil=NULL;

    // Find FLOOR
    while(curr!=NULL) {

        if(curr->key==budget) {
            floor=curr;
            ceil=curr;
            break;
        }

        else if(curr->key<budget) {
            floor=curr;
            curr=curr->right;
        }

        else {
            curr=curr->left;
        }
    }

    // Find CEILING separately
    curr=tree;

    while(curr!=NULL) {

        if(curr->key==budget) {
            ceil=curr;
            break;
        }

        else if(curr->key>budget) {
            ceil=curr;
            curr=curr->left;
        }

        else {
            curr=curr->right;
        }
    }

    cout << "Exact Match: ";

    if(search(tree,budget)) {
        cout << budget << "\n";
    }
    else {
        cout << "Not Available\n";
    }

    if(floor!=NULL) {
        cout << "Best Property Within Budget: "
             << floor->key << "\n";
    }
    else {
        cout << "Best Property Within Budget: Not Available\n";
    }

    if(ceil!=NULL) {
        cout << "Closest Property Above Budget: "
             << ceil->key << "\n";
    }
    else {
        cout << "Closest Property Above Budget: Not Available\n";
    }

    // Find closest property
    if(floor==NULL && ceil==NULL) {
        cout << "No Properties Available\n";
    }

    else if(floor==NULL) {
        cout << "Recommended Property: " << ceil->key << "\n";
        cout << "Price Difference: " << ceil->key-budget << "\n";
    }

    else if(ceil==NULL) {
        cout << "Recommended Property: " << floor->key << "\n";
        cout << "Price Difference: " << budget-floor->key << "\n";
    }

    else {
        int diffFloor=budget-floor->key;
        int diffCeil=ceil->key-budget;

        if(diffFloor<=diffCeil) {
            cout << "Recommended Property: " << floor->key << "\n";
            cout << "Price Difference: " << diffFloor << "\n";
        }
        else {
            cout << "Recommended Property: " << ceil->key << "\n";
            cout << "Price Difference: " << diffCeil << "\n";
        }
    }
}

int main() {

    Node* root=NULL;

    int prices[]={500,300,800,200,400,700,900};
    int n=7;

    for(int i=0;i<n;i++) {
        root=insert(root,prices[i]);
    }

    cout << "Available Properties:\n";
    inorder(root);
    cout << "\n";

    cheapest(root);
    expensive(root);

    int budget;

    cout << "Enter Customer Budget: ";
    cin >> budget;

    property(root,budget);

    return 0;
}
