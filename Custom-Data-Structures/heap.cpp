#include <iostream>
#include <vector>
#include <stdexcept> // For std::out_of_range
using namespace std;

class MyHeap {
private:
    vector<int> heap; // Underlying dynamic array storing the Complete Binary Tree
    bool isMinHeap;   // true = Min-Heap (smallest at top), false = Max-Heap (largest at top)

    // Helper: Returns true if childValue should sit ABOVE parentValue
    bool hasHigherPriority(int childValue, int parentValue) {
        if (isMinHeap) {
            return childValue < parentValue; // Min-Heap: smaller value bubbles up
        } else {
            return childValue > parentValue; // Max-Heap: larger value bubbles up
        }
    }

    // Moves element at 'idx' UP until heap property is restored -> O(log N)
    void heapifyUp(int idx) {
        while (idx > 0) {
            int parent = (idx - 1) / 2;

            // If child has higher priority than parent, swap them and keep moving up
            if (hasHigherPriority(heap[idx], heap[parent])) {
                swap(heap[idx], heap[parent]);
                idx = parent;
            } else {
                break; // Heap property satisfied!
            }
        }
    }

    // Moves element at 'idx' DOWN until heap property is restored -> O(log N)
    void heapifyDown(int idx) {
        int n = heap.size();

        while (true) {
            int left = 2 * idx + 1;
            int right = 2 * idx + 2;
            int best = idx; // Tracks index of highest-priority node among {idx, left, right}

            if (left < n && hasHigherPriority(heap[left], heap[best])) {
                best = left;
            }
            if (right < n && hasHigherPriority(heap[right], heap[best])) {
                best = right;
            }

            // If a child had higher priority than current node, swap and continue sinking
            if (best != idx) {
                swap(heap[idx], heap[best]);
                idx = best;
            } else {
                break; // Node is in its valid spot!
            }
        }
    }

    // Floyd's Bottom-Up Heap Construction -> O(N) linear time!
    void buildHeap() {
        int n = heap.size();
        // Start from the last non-leaf node (n/2 - 1) and sink each node down
        // All leaf nodes (indices n/2 to n-1) are skipped because they have 0 children
        for (int i = (n / 2) - 1; i >= 0; i--) {
            heapifyDown(i);
        }
    }

public:
    // Constructor 1: Creates an empty Min-Heap (default) or Max-Heap
    MyHeap(bool minHeap = true) {
        isMinHeap = minHeap;
    }

    // Constructor 2: Builds a heap from an existing vector in O(N) time
    MyHeap(const vector<int>& arr, bool minHeap = true) {
        isMinHeap = minHeap;
        heap = arr;
        buildHeap();
    }

    // 1. PUSH: Adds a new value to the end and bubbles it up -> O(log N)
    void push(int val) {
        heap.push_back(val);
        heapifyUp(heap.size() - 1);
    }

    // 2. TOP: Returns the minimum (or maximum) element at index 0 -> O(1)
    int top() const {
        if (heap.empty()) {
            throw out_of_range("Heap is empty!");
        }
        return heap[0];
    }

    // 3. POP: Removes the root element by moving the last element to index 0 and sinking it -> O(log N)
    void pop() {
        if (heap.empty()) {
            throw out_of_range("Heap is empty!");
        }
        heap[0] = heap.back(); // Move last element to root
        heap.pop_back();       // Shrink array by 1
        if (!heap.empty()) {
            heapifyDown(0);    // Restore heap order from root downward
        }
    }

    // 4. UTILITY METHODS: size(), empty(), and display()
    int size() const { return heap.size(); }
    bool empty() const { return heap.empty(); }

    void display() const {
        cout << (isMinHeap ? "MinHeap" : "MaxHeap") << " [Size: " << heap.size() << "]: [ ";
        for (int x : heap) {
            cout << x << " ";
        }
        cout << "]\n";
    }
};

int main() {
    // === 1. MIN-HEAP DEMO (Inserting one by one) ===
    cout << "=== 1. Min-Heap (push, top, pop) ===\n";
    MyHeap minHeap(true); // true = Min-Heap
    minHeap.push(40);
    minHeap.push(15);
    minHeap.push(30);
    minHeap.push(10);
    minHeap.push(25);
    minHeap.display();

    cout << "Top (smallest): " << minHeap.top() << "\n"; // 10
    minHeap.pop();
    cout << "Top after pop(): " << minHeap.top() << "\n"; // 15
    minHeap.display();

    // === 2. MAX-HEAP DEMO ===
    cout << "\n=== 2. Max-Heap ===\n";
    MyHeap maxHeap(false); // false = Max-Heap
    maxHeap.push(40);
    maxHeap.push(15);
    maxHeap.push(30);
    maxHeap.push(50);
    maxHeap.display();

    cout << "Popping all from Max-Heap: ";
    while (!maxHeap.empty()) {
        cout << maxHeap.top() << " ";
        maxHeap.pop();
    }
    cout << "\n";

    // === 3. O(N) FAST HEAP CONSTRUCTION FROM VECTOR ===
    cout << "\n=== 3. O(N) Build Heap from Unsorted Vector ===\n";
    vector<int> unsorted = {70, 60, 50, 40, 30, 20, 10};
    MyHeap fastMinHeap(unsorted, true);
    fastMinHeap.display(); // Top is immediately 10!

    return 0;
}
