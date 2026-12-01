#include<iostream>
#include<algorithm>
#include<cstdlib>
using namespace std;

class AVL {
    public:
        int height;
        int val;
        AVL* left;
        AVL* right;

        AVL(int v) {
            val=v;
            height=1;
            left=NULL;
            right=NULL;
        }
};

int height(AVL* tree);
void update(AVL* tree);
int balance(AVL* tree);

void update(AVL* tree) {
    if(tree==NULL) return;
    tree->height = 1+max(height(tree->left), height(tree->right));
}

AVL* left(AVL* x) {
    AVL* y=x->right;
    AVL* T1=y->left;

    y->left=x;
    x->right=T1;

    update(x);
    update(y);
    return y;
}

int height(AVL* tree) {
    return (tree? tree->height: 0);
}

int balance(AVL* tree) {
    return (tree? height(tree->left)-height(tree->right): 0);
}

AVL* right(AVL* x) {
    AVL* y=x->left;
    AVL* T2=y->right;

    y->right=x;
    x->left=T2;

    update(x);
    update(y);

    return y;

}

AVL* fun(AVL* tree) {
    if(tree==NULL) return NULL;

    update(tree);
    int b = balance(tree);

    if (b>1 && balance(tree->left)>=0) {
        cout << "LL Imbalance Detected at Node "
             << tree->val << "\n";
        cout << "Right Rotation Performed\n";

        return right(tree);
    }

    else if (b<-1 && balance(tree->right)<=0) {
        cout << "RR Imbalance Detected at Node "
             << tree->val << "\n";
        cout << "Left Rotation Performed\n";

        return left(tree);
    }

    else if (b>1 && balance(tree->left)<0) {
        cout << "LR Imbalance Detected at Node "
             << tree->val << "\n";

        tree->left=left(tree->left);
        return right(tree);
    }

    else if (b<-1 && balance(tree->right)>0) {
        cout << "RL Imbalance Detected at Node "
             << tree->val << "\n";

        tree->right=right(tree->right);
        return left(tree);
    }
    return tree;
}

AVL* Delete(int v, AVL* tree) {
    if(tree==NULL) return NULL;

    if(tree->val<v) {
        tree->right=Delete(v, tree->right);
    }
    else if (tree->val>v) {
        tree->left=Delete(v, tree->left);
    }
    else {
        if (tree->left==NULL && tree->right==NULL) {
            delete(tree);
            tree=NULL;
        }
        else if (tree->left==NULL || tree->right==NULL) {
            AVL* temp;

            if(tree->left!=NULL)
                temp=tree->left;
            else
                temp=tree->right;

            delete tree;
            return temp;
        }
        else {
            AVL* curr=tree->right;
            while(curr->left!=NULL) curr=curr->left;
            tree->val=curr->val;
            tree->right=Delete(curr->val, tree->right);
        }
    }
    return fun(tree);
}


AVL* insert (AVL* tree, int v) {
    if(tree==NULL) return new AVL(v);
    if (tree->val<v) tree->right=insert(tree->right, v);
    else if (tree->val > v) tree->left=insert(tree->left, v);
    else return tree;

    update(tree);
    tree=fun(tree);
    return tree;
}

void preorder(AVL* tree) {
    if(tree==NULL) return;

    cout << tree->val << " ";
    preorder(tree->left);
    preorder(tree->right);
}

bool search(AVL* tree, int v) {
    if(tree==NULL) return false;

    if(tree->val==v) return true;

    if(v<tree->val)
        return search(tree->left,v);

    return search(tree->right,v);
}

int countNodes(AVL* tree) {
    if(tree==NULL) return 0;

    return 1+countNodes(tree->left)+countNodes(tree->right);
}

bool isBalanced(AVL* tree) {
    if(tree==NULL) return true;

    if(abs(balance(tree))>1) return false;

    return isBalanced(tree->left) &&
           isBalanced(tree->right);
}

int main() {

    AVL* root=NULL;

    int n,v;

    cout << "Number of Bookings: ";
    cin >> n;

    cout << "Booking IDs:\n";

    for(int i=0;i<n;i++) {
        cin >> v;
        root=insert(root,v);
    }

    cout << "\nInitial Preorder Traversal:\n";
    preorder(root);

    cout << "\nInitial Tree Height: "
         << height(root) << "\n";

    int id;

    cout << "\nBooking ID to Cancel: ";
    cin >> id;

    if(search(root,id)) {

        root=Delete(id,root);

        cout << "Booking " << id
             << " Cancelled Successfully\n";

        cout << "\nUpdated Preorder Traversal:\n";
        preorder(root);

        cout << "\nUpdated Tree Height: "
             << height(root) << "\n";

        cout << "Remaining Reservations: "
             << countNodes(root) << "\n";

        if(isBalanced(root))
            cout << "Tree Status: Balanced\n";
        else
            cout << "Tree Status: Unbalanced\n";
    }
    else {
        cout << "Booking ID Not Found\n";
    }

    return 0;
}