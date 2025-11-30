#include <iostream>
#include <vector>
using namespace std;

class PriorityQueue {
    vector<int> heap;

    int parent(int i) { return (i - 1) / 2; }
    int left(int i) { return 2 * i + 1; }
    int right(int i) { return 2 * i + 2; }

    void heapifyDown(int i) {
        int n = heap.size();
        int largest = i;
        int l = left(i);
        int r = right(i);

        if (l < n && heap[l] > heap[largest]) largest = l;
        if (r < n && heap[r] > heap[largest]) largest = r;

        if (largest != i) {
            swap(heap[i], heap[largest]);
            heapifyDown(largest);
        }
    }

    void heapifyUp(int i) {
        while (i != 0 && heap[parent(i)] < heap[i]) {
            swap(heap[i], heap[parent(i)]);
            i = parent(i);
        }
    }

public:
    bool empty() {
        return heap.empty();
    }

    int size() {
        return heap.size();
    }

    void push(int val) {
        heap.push_back(val);
        heapifyUp(heap.size() - 1);
    }

    int top() {
        if (heap.empty()) {
            cout << "Priority queue is empty\n";
            return -1;
        }
        return heap[0];
    }

    void pop() {
        if (heap.empty()) {
            cout << "Priority queue is empty\n";
            return;
        }
        heap[0] = heap.back();
        heap.pop_back();
        if (!heap.empty())
            heapifyDown(0);
    }

    void display() {
        for (int x : heap) cout << x << " ";
        cout << endl;
    }
};

int main() {
    PriorityQueue pq;
    int choice, val;

    while (true) {
        cout << "\n1. Insert\n2. Get Max\n3. Remove Max\n4. Display\n5. Size\n6. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) {
            cout << "Enter value: ";
            cin >> val;
            pq.push(val);
        } else if (choice == 2) {
            cout << "Max: " << pq.top() << endl;
        } else if (choice == 3) {
            pq.pop();
        } else if (choice == 4) {
            pq.display();
        } else if (choice == 5) {
            cout << "Size: " << pq.size() << endl;
        } else if (choice == 6) {
            break;
        } else {
            cout << "Invalid choice\n";
        }
    }

    return 0;
}

