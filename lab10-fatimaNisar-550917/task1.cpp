#include <iostream>
using namespace std;

// Singly Linked List of containers
struct Container {
    int id;
    int weight;
    Container* next;
};

class ContainerList {
public:
    Container* head;
    Container* tail;
    int count;
    int totalWeight;

    ContainerList() : head(0), tail(0), count(0), totalWeight(0) {}

    void append(int id, int weight) {
        Container* n = new Container;
        n->id = id; n->weight = weight; n->next = 0;
        if (!head) head = tail = n;
        else { tail->next = n; tail = n; }
        count++;
        totalWeight += weight;
    }

    ~ContainerList() {
        while (head) { Container* t = head; head = head->next; delete t; }
    }
};

// Queue of trucks
struct Truck {
    int truckNo;
    int remaining;     // remaining capacity
    int* loaded;       // container ids loaded on this truck
    int loadedCount;
    Truck* next;
};

class TruckQueue {
public:
    Truck* front;
    Truck* rear;
    int size;

    TruckQueue() : front(0), rear(0), size(0) {}

    void enqueue(int truckNo, int capacity, int maxContainers) {
        Truck* t = new Truck;
        t->truckNo = truckNo;
        t->remaining = capacity;
        t->loaded = new int[maxContainers];
        t->loadedCount = 0;
        t->next = 0;
        if (!rear) front = rear = t;
        else { rear->next = t; rear = t; }
        size++;
    }

    ~TruckQueue() {
        while (front) { Truck* t = front; front = front->next; delete[] t->loaded; delete t; }
    }
};

// ---------- Backtracking ----------
// cur           : current container (node of the linked list) to place
// remWeight     : total weight of containers from 'cur' to the end of the list
// remCapacity   : total remaining capacity of all trucks in the queue

bool solve(Container* cur, int remWeight, int remCapacity, TruckQueue& q) {
    if (cur == 0) return true;                 // every container placed

    // remaining list weight exceeds total remaining capacity of trucks
    if (remWeight > remCapacity) return false;

    int w = cur->weight;
    for (Truck* t = q.front; t != 0; t = t->next) {
        // this truck cannot fit the current container
        if (w > t->remaining) continue;

        // Symmetry pruning: an earlier truck with identical remaining capacity
        bool duplicate = false;
        for (Truck* p = q.front; p != t; p = p->next)
            if (p->remaining == t->remaining) { duplicate = true; break; }
        if (duplicate) continue;

        // choose
        t->remaining -= w;
        t->loaded[t->loadedCount++] = cur->id;

        if (solve(cur->next, remWeight - w, remCapacity - w, q)) return true;

        // (backtrack)
        t->loadedCount--;
        t->remaining += w;
    }
    return false;
}

int main() {
    int n, trucks, W;
    cout << "Enter number of containers: ";
    cin >> n;
    ContainerList list;
    cout << "Enter container id and weight (tons) for each container:\n";
    for (int i = 0; i < n; i++) {
        int id, wt;
        cout << "Container " << i + 1 << ": ";
        cin >> id >> wt;
        list.append(id, wt);
    }
    cout << "Enter number of trucks in the queue: ";
    cin >> trucks;
    cout << "Enter maximum capacity W of each truck (tons): ";
    cin >> W;

    TruckQueue q;
    for (int i = 1; i <= trucks; i++) q.enqueue(i, W, n > 0 ? n : 1);

    if (solve(list.head, list.totalWeight, trucks * W, q)) {
        cout << "\nAll containers can be loaded. Assignment:\n";
        for (Truck* t = q.front; t != 0; t = t->next) {
            cout << "Truck " << t->truckNo << ": ";
            if (t->loadedCount == 0) cout << "(empty)";
            for (int i = 0; i < t->loadedCount; i++) cout << "C" << t->loaded[i] << " ";
            cout << " | load = " << (W - t->remaining) << "/" << W << " tons\n";
        }
    } else {
        cout << "\nInsufficient truck capacity.\n";
    }
    return 0;
}
