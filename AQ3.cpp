#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* left;
    Node* right;

    Node(int value) {
        data = value;
        left = right = nullptr;
    }
};

class BST {
    Node* root;

    Node* insertRec(Node* node, int val) {
        if (!node) return new Node(val);
        if (val < node->data)
            node->left = insertRec(node->left, val);
        else if (val > node->data)
            node->right = insertRec(node->right, val);
        return node;
    }

    Node* findMinNode(Node* node) {
        while (node && node->left)
            node = node->left;
        return node;
    }

    Node* deleteRec(Node* node, int val) {
        if (!node) return nullptr;
        if (val < node->data)
            node->left = deleteRec(node->left, val);
        else if (val > node->data)
            node->right = deleteRec(node->right, val);
        else {
            if (!node->left) {
                Node* temp = node->right;
                delete node;
                return temp;
            }
            else if (!node->right) {
                Node* temp = node->left;
                delete node;
                return temp;
            }
            Node* temp = findMinNode(node->right);
            node->data = temp->data;
            node->right = deleteRec(node->right, temp->data);
        }
        return node;
    }

    void inorderRec(Node* node) {
        if (!node) return;
        inorderRec(node->left);
        cout << node->data << " ";
        inorderRec(node->right);
    }

    int maxDepthRec(Node* node) {
        if (!node) return 0;
        int left = maxDepthRec(node->left);
        int right = maxDepthRec(node->right);
        return 1 + (left > right ? left : right);
    }

    int minDepthRec(Node* node) {
        if (!node) return 0;
        if (!node->left && !node->right) return 1;
        if (!node->left) return 1 + minDepthRec(node->right);
        if (!node->right) return 1 + minDepthRec(node->left);
        int left = minDepthRec(node->left);
        int right = minDepthRec(node->right);
        return 1 + (left < right ? left : right);
    }

public:
    BST() {
        root = nullptr;
    }

    void insert(int val) {
        root = insertRec(root, val);
    }

    void deleteValue(int val) {
        root = deleteRec(root, val);
    }

    void inorder() {
        inorderRec(root);
        cout << endl;
    }

    int maxDepth() {
        return maxDepthRec(root);
    }

    int minDepth() {
        return minDepthRec(root);
    }
};

int main() {
    BST tree;
    int choice, val;

    while (true) {
        cout << "\n1. Insert";
        cout << "\n2. Delete";
        cout << "\n3. Inorder Traversal";
        cout << "\n4. Maximum Depth";
        cout << "\n5. Minimum Depth";
        cout << "\n6. Exit";
        cout << "\nEnter choice: ";
        cin >> choice;

        if (choice == 1) {
            cout << "Enter value: ";
            cin >> val;
            tree.insert(val);
        }
        else if (choice == 2) {
            cout << "Enter value: ";
            cin >> val;
            tree.deleteValue(val);
        }
        else if (choice == 3) {
            tree.inorder();
        }
        else if (choice == 4) {
            cout << tree.maxDepth() << endl;
        }
        else if (choice == 5) {
            cout << tree.minDepth() << endl;
        }
        else if (choice == 6) {
            return 0;
        }
        else {
            cout << "Invalid choice\n";
        }
    }
}
