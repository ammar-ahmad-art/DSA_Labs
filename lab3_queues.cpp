#include <iostream>
#include <vector>
#include <queue>

using namespace std;

// Circular Queue with fixed capacity
template <class T>
class CircularQueue {
private:
    T* arr;
    int capacity;
    int frontIndex;
    int rearIndex;
    int count;

public:
    CircularQueue(int size) {
        capacity = size;
        arr = new T[capacity];
        frontIndex = 0;
        rearIndex = -1;
        count = 0;
    }

    ~CircularQueue() {
        delete[] arr;
    }

    bool isEmpty() {
        return count == 0;
    }

    bool isFull() {
        return count == capacity;
    }

    void enqueue(T value) {
        if (isFull()) {
            cout << "Queue is full.\n";
            return;
        }

        rearIndex = (rearIndex + 1) % capacity;
        arr[rearIndex] = value;
        count++;
    }

    void dequeue() {
        if (isEmpty()) {
            cout << "Queue is empty.\n";
            return;
        }

        frontIndex = (frontIndex + 1) % capacity;
        count--;
    }

    T front() {
        return arr[frontIndex];
    }

    int size() {
        return count;
    }
};

// Truck information
struct Truck {
    int id;
    int arrival;
    int priority;
};

// Higher priority number means more urgent.
// If priorities are equal, the earlier arrival is served first.
struct ComparePriority {
    bool operator()(Truck a, Truck b) {
        if (a.priority == b.priority)
            return a.arrival > b.arrival;

        return a.priority < b.priority;
    }
};

// Function to demonstrate circular queue
void testCircularQueue() {
    cout << "\n--- Circular Queue Demonstration ---\n";

    CircularQueue<int> q(5);

    q.enqueue(10);
    q.enqueue(20);
    q.enqueue(30);

    cout << "Front element: " << q.front() << endl;

    q.dequeue();
    q.enqueue(40);
    q.enqueue(50);

    cout << "Front after dequeue and enqueue: " << q.front() << endl;
    cout << "Queue size: " << q.size() << endl;
    cout << "Is queue full? ";

    if (q.isFull())
        cout << "Yes\n";
    else
        cout << "No\n";

    cout << "Is queue empty? ";

    if (q.isEmpty())
        cout << "Yes\n";
    else
        cout << "No\n";
}

// Simulate the grain silo service system
// priorityMode = false means FIFO
// priorityMode = true means priority-based service
double simulateSilo(int numberOfBays, bool priorityMode) {
    const int totalTrucks = 10;
    const int serviceTime = 4;

    // Fixed arrival times are used instead of random libraries.
    int arrivalTimes[totalTrucks] = {0, 1, 2, 3, 5, 6, 7, 8, 10, 11};

    // Priority 2 = perishable, Priority 1 = normal
    int priorities[totalTrucks] = {1, 2, 1, 2, 1, 1, 2, 1, 2, 1};

    Truck trucks[totalTrucks];

    for (int i = 0; i < totalTrucks; i++) {
        trucks[i].id = i + 1;
        trucks[i].arrival = arrivalTimes[i];
        trucks[i].priority = priorities[i];
    }

    int bayFreeAt[3] = {0, 0, 0};
    int nextTruck = 0;
    int completed = 0;
    int currentTime = 0;
    int totalWaitingTime = 0;

    queue<Truck> fifoQueue;
    priority_queue<Truck, vector<Truck>, ComparePriority> priorityQueue;

    while (completed < totalTrucks) {

        // Add all trucks that have arrived by current time.
        while (nextTruck < totalTrucks &&
               trucks[nextTruck].arrival <= currentTime) {

            if (priorityMode)
                priorityQueue.push(trucks[nextTruck]);
            else
                fifoQueue.push(trucks[nextTruck]);

            nextTruck++;
        }

        bool truckStarted = false;

        // Check each unloading bay.
        for (int bay = 0; bay < numberOfBays; bay++) {
            if (bayFreeAt[bay] <= currentTime) {

                if (priorityMode && !priorityQueue.empty()) {
                    Truck t = priorityQueue.top();
                    priorityQueue.pop();

                    totalWaitingTime += currentTime - t.arrival;
                    bayFreeAt[bay] = currentTime + serviceTime;
                    completed++;
                    truckStarted = true;
                }
                else if (!priorityMode && !fifoQueue.empty()) {
                    Truck t = fifoQueue.front();
                    fifoQueue.pop();

                    totalWaitingTime += currentTime - t.arrival;
                    bayFreeAt[bay] = currentTime + serviceTime;
                    completed++;
                    truckStarted = true;
                }
            }
        }

        if (completed == totalTrucks)
            break;

        // Move time forward.
        if (truckStarted)
            continue;

        currentTime++;
    }

    return (double)totalWaitingTime / totalTrucks;
}

int main() {
    testCircularQueue();

    cout << "\n--- Grain Silo Simulation ---\n";
    cout << "Each truck needs 4 time units for unloading.\n";
    cout << "Perishable trucks have higher priority.\n\n";

    cout << "Number of Bays\tFIFO Average Wait\tPriority Average Wait\n";

    for (int bays = 1; bays <= 3; bays++) {
        double fifoWaiting = simulateSilo(bays, false);
        double priorityWaiting = simulateSilo(bays, true);

        cout << bays << "\t\t"
             << fifoWaiting << "\t\t\t"
             << priorityWaiting << endl;
    }

    cout << "\nSimulation completed.\n";

    return 0;
}
