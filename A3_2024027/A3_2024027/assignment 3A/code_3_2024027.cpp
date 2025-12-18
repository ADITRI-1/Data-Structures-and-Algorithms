#include <iostream>
#include <sstream>
using namespace std;

struct node {
    int val;
    node *l;
    node *r;
    node(int x) : val(x), l(NULL), r(NULL) {}
};

node* add(node* root, int val) {
    if (!root) return new node(val);
    if (val < root->val) root->l = add(root->l, val);
    else root->r = add(root->r, val);
    return root;
}

void convert(node* root, int& sum) {
    if (!root) return;
    convert(root->r, sum);
    root->val += sum;
    sum = root->val;
    convert(root->l, sum);
}

node* bst(node* root) {
    int sum = 0;
    convert(root, sum);
    return root;
}

void printing(node* root) {
    if (!root) return;
    printing(root->l);
    cout << root->val << " ";
    printing(root->r);
}

int main() {
    string line;
    getline(cin, line);
    stringstream ss(line);

    node* root = nullptr;
    int val;

    while (ss >> val) {
        root = add(root, val);
    }

    bst(root);
    printing(root);
    cout << endl;

    return 0;
}

