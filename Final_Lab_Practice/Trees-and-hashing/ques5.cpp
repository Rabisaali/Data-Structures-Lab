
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

void inorder(Node* tree) {
    if(tree==NULL) return;

    inorder(tree->left);
    cout << tree->key << " ";
    inorder(tree->right);
}

void preorder(Node* tree) {
    if(tree==NULL) return;
    cout << tree->key << " ";
    preorder(tree->left);
    preorder(tree->right);
}

int height(Node* tree) {
    if (tree==NULL) return 0;
    return (1+max(height(tree->right), height(tree->left)));
}

void count(Node* tree, int& leaf, int& nonleaf) {
    if(tree==NULL) {
        //leaf++;
        return;
    }
    if(tree->left==NULL && tree->right==NULL) leaf++;
    else nonleaf++;
    count(tree->right, leaf, nonleaf);
    count(tree->left, leaf, nonleaf);
}

bool balanced(Node* tree) {
    if(tree==NULL) return true;

    int l=height(tree->left);
    int r=height(tree->right);

    if (abs(l-r)>1) return false;
    
    return (balanced(tree->left) && balanced(tree->right));
}

Node* fun(int arr[], int low, int high) {
    while(low>high) {
        return NULL;
    }
        int mid = low+(high-low)/2;
        Node* tree = new Node(arr[mid]);
        tree->left = fun(arr, low, mid-1);
        tree->right = fun(arr, mid+1, high);
    return tree;
}

void store(Node* tree, int arr[], int& i) {
    if(tree==NULL) return;

    store(tree->left, arr, i);
    arr[i++]=tree->key;
    store(tree->right, arr, i);
}

int main() {

    Node* root=NULL;

    int n;

    cout << "Number of Documents: ";
    cin >> n;

    int* arr=new int[n];

    cout << "Document IDs:\n";

    for(int i=0;i<n;i++) {
        cin >> arr[i];
        root=insert(root, arr[i]);
    }

    // PART A

    cout << "\nOriginal Inorder Traversal:\n";
    inorder(root);

    int h1=height(root);

    cout << "\nOriginal Tree Height: " << h1 << "\n";

    int leaf=0, nonleaf=0;

    count(root, leaf, nonleaf);

    cout << "Leaf Nodes: " << leaf << "\n";
    cout << "Non-Leaf Nodes: " << nonleaf << "\n";

    if(balanced(root)) {
        cout << "Tree Status: Balanced\n";
    }
    else {
        cout << "Tree Status: Unbalanced\n";
    }

    // PART B

    int* sorted=new int[n];

    int i=0;

    store(root, sorted, i);

    Node* newRoot=fun(sorted, 0, n-1);

    cout << "\nReconstructed Preorder Traversal:\n";
    preorder(newRoot);

    int h2=height(newRoot);

    cout << "\nNew Tree Height: " << h2 << "\n";

    cout << "Height Reduction: " << h1-h2 << "\n";

    if(balanced(newRoot)) {
        cout << "Tree Status: Balanced\n";
    }
    else {
        cout << "Tree Status: Unbalanced\n";
    }

    // Verify all IDs are preserved

    int* verify=new int[n];

    int j=0;

    store(newRoot, verify, j);

    bool same=true;

    for(int k=0;k<n;k++) {
        if(sorted[k]!=verify[k]) {
            same=false;
            break;
        }
    }

    if(same && j==n) {
        cout << "All Document IDs Preserved\n";
    }
    else {
        cout << "Document IDs Not Preserved\n";
    }

    delete[] arr;
    delete[] sorted;
    delete[] verify;

    return 0;
}