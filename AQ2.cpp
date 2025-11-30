#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* left;
    Node* right;

    Node(int value) {
        data = value;
        left = right = NULL;
    }
};

class BST {
    Node* root;

public:
    BST() {
        root = NULL;
    }

    Node* insertRec(Node* node, int val) {
        if (!node) return new Node(val);
        if (val < node->data)
            node->left = insertRec(node->left, val);
        else
            node->right = insertRec(node->right, val);
        return node;
    }

    void insert(int val) {
        root = insertRec(root, val);
    }

    void findMax() {
        if (!root) {
            cout << "\nTree is empty\n";
            return;
        }
        Node* temp = root;
        while (temp->right)
            temp = temp->right;
        cout << "\nMax is " << temp->data << endl;
    }

    void findMin() {
        if (!root) {
            cout << "\nTree is empty\n";
            return;
        }
        Node* temp = root;
        while (temp->left)
            temp = temp->left;
        cout << "\nMin is " << temp->data << endl;
    }

    Node* searchIter(Node* node, int val) {
        while (node) {
            if (node->data == val) return node;
            node = (val < node->data) ? node->left : node->right;
        }
        return NULL;
    }

    Node* searchRec(Node* node, int val) {
        if (!node || node->data == val) return node;
        if (val < node->data) return searchRec(node->left, val);
        return searchRec(node->right, val);
    }

    Node* treeMinimum(Node* node) {
        if (!node) return NULL;
        while (node->left)
            node = node->left;
        return node;
    }

    Node* treeMaximum(Node* node) {
        if (!node) return NULL;
        while (node->right)
            node = node->right;
        return node;
    }

    void inorderSuccessor(int val) {
        Node* x = searchRec(root, val);
        if (!x) {
            cout << "Value " << val << " not found\n";
            return;
        }

        if (x->right != NULL) {
            cout << "Inorder successor of " << val << " is "
                 << treeMinimum(x->right)->data << endl;
            return;
        }

        Node* y = root;
        Node* succ = NULL;
        while (y) {
            if (x->data < y->data) {
                succ = y;
                y = y->left;
            } else if (x->data > y->data) {
                y = y->right;
            } else break;
        }

        if (succ)
            cout << "Inorder successor of " << val << " is "
                 << succ->data << endl;
        else
            cout << "No inorder successor for " << val << endl;
    }

    void inorderPredecessor(int val) {
        Node* x = searchRec(root, val);
        if (!x) {
            cout << "Value " << val << " not found\n";
            return;
        }

        if (x->left != NULL) {
            cout << "Inorder predecessor of " << val << " is "
                 << treeMaximum(x->left)->data << endl;
            return;
        }

        Node* y = root;
        Node* pred = NULL;
        while (y) {
            if (x->data > y->data) {
                pred = y;
                y = y->right;
            } else if (x->data < y->data) {
                y = y->left;
            } else break;
        }

        if (pred)
            cout << "Inorder predecessor of " << val << " is "
                 << pred->data << endl;
        else
            cout << "No inorder predecessor for " << val << endl;
    }
};

int main() {
    BST obj;
    obj.insert(5);
    obj.insert(3);
    obj.insert(2);
    obj.insert(4);
    obj.insert(7);
    obj.insert(6);
    obj.insert(8);

    obj.findMax();
    obj.findMin();

    obj.inorderPredecessor(5);
    obj.inorderSuccessor(5);

    return 0;
}

