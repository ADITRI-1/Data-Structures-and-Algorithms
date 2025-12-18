#include<iostream>
using namespace std;
struct node {
    int data;
    node* l;
    node* r;
    node(int val) {
        data = val;
        l = nullptr;
        r = nullptr;
    }
};
int indexx(int inorder[], int si, int ei, int value) {
    for(int i = si; i <= ei; i++) {
        if(inorder[i] == value) {
            return i;
        }
    }
    return -1;
}

node* build(int preorder[], int sp, int ep,
            int inorder[], int si, int ei, bool& valid) {
    
    if(sp > ep || si > ei) {
        return nullptr;
    }

    node* root = new node(preorder[sp]);
    int inRoot = indexx(inorder, si, ei, root->data);
    
    if(inRoot == -1) {
        valid = false;
        return nullptr;
    }

    int leftSize = inRoot - si;

    root->l = build(preorder, sp + 1, sp + leftSize,
                    inorder, si, inRoot - 1, valid);
    
    root->r = build(preorder, sp + leftSize + 1, ep,
                    inorder, inRoot + 1, ei, valid);

    return root;
}

void printt(node* root) {
    if (!root) {
        cout << "[]" << endl;
        return;
    }

    node* queue[1000];
    int front = 0, rear = 0;
    int lastIndex = 0;

    queue[rear++] = root;

    string output[2000];

    while (front < rear) {
        node* current = queue[front++];

        if (current) {
            output[lastIndex++] = to_string(current->data);
            queue[rear++] = current->l;
            queue[rear++] = current->r;
        } else {
            output[lastIndex++] = "null";
        }
    }
    int end = lastIndex - 1;
    while (end >= 0 && output[end] == "null") {
        end--;
    }

    cout << "[";
    for (int i = 0; i <= end; i++) {
        cout << output[i];
        if (i != end) cout << ", ";
    }
    cout << "]" << endl;
}

bool isValid(int preorder[], int inorder[], int n) {
    for(int i = 0; i < n; i++) {
        bool found = false;
        for(int j = 0; j < n; j++) {
            if(preorder[i] == inorder[j]) {
                found = true;
                break;
            }
        }
        if(!found) return false;
    }
    return true;
}

int main() {
    int n1, n2;
    cout << "Number of nodes in preorder: ";
    cin >> n1;

    int preorder[1000];
    cout << "Preorder traversal: ";
    for(int i = 0; i < n1; i++) {
        cin >> preorder[i];
    }

    cout << "Number of nodes in inorder: ";
    cin >> n2;

    int inorder[1000];
    cout << "Inorder traversal: ";
    for(int i = 0; i < n2; i++) {
        cin >> inorder[i];
    }

    if(n1 != n2) {
        cout << "Unable to construct a valid binary tree." << endl;
        return 0;
    }

    if(!isValid(preorder, inorder, n1)) {
        cout << "Unable to construct a valid binary tree." << endl;
        return 0;
    }

    bool valid = true;
    node* root = build(preorder, 0, n1 - 1, inorder, 0, n2 - 1, valid);

    if(!valid) {
        cout << "Unable to construct a valid binary tree." << endl;
    } else {
        printt(root);
    }

    return 0;
}