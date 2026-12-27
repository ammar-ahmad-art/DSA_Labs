#include <iostream>
#include <string>

using namespace std;

// ---------------- SINGLY LINKED LIST ----------------
class SinglyList {
private:
    struct Node {
        int data;
        Node* next;

        Node(int value) {
            data = value;
            next = NULL;
        }
    };

    Node* head;

    Node* reverseRecursiveHelper(Node* current) {
        if (current == NULL || current->next == NULL)
            return current;

        Node* newHead = reverseRecursiveHelper(current->next);
        current->next->next = current;
        current->next = NULL;

        return newHead;
    }

public:
    SinglyList() {
        head = NULL;
    }

    ~SinglyList() {
        removeCycle();
        while (head != NULL) {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
    }

    void insertAtHead(int value) {
        Node* newNode = new Node(value);
        newNode->next = head;
        head = newNode;
    }

    void insertAtTail(int value) {
        Node* newNode = new Node(value);

        if (head == NULL) {
            head = newNode;
            return;
        }

        Node* temp = head;
        while (temp->next != NULL)
            temp = temp->next;

        temp->next = newNode;
    }

    void insertAtPosition(int value, int position) {
        if (position <= 1) {
            insertAtHead(value);
            return;
        }

        Node* temp = head;
        for (int i = 1; i < position - 1 && temp != NULL; i++)
            temp = temp->next;

        if (temp == NULL) {
            cout << "Invalid position.\n";
            return;
        }

        Node* newNode = new Node(value);
        newNode->next = temp->next;
        temp->next = newNode;
    }

    void deleteByValue(int value) {
        if (head == NULL) {
            cout << "List is empty.\n";
            return;
        }

        if (head->data == value) {
            Node* temp = head;
            head = head->next;
            delete temp;
            return;
        }

        Node* temp = head;
        while (temp->next != NULL && temp->next->data != value)
            temp = temp->next;

        if (temp->next == NULL) {
            cout << "Value not found.\n";
            return;
        }

        Node* nodeToDelete = temp->next;
        temp->next = nodeToDelete->next;
        delete nodeToDelete;
    }

    bool search(int value) {
        Node* temp = head;

        while (temp != NULL) {
            if (temp->data == value)
                return true;
            temp = temp->next;
        }

        return false;
    }

    void display() {
        Node* temp = head;

        while (temp != NULL) {
            cout << temp->data << " -> ";
            temp = temp->next;
        }

        cout << "NULL\n";
    }

    void reverseIterative() {
        Node* previous = NULL;
        Node* current = head;

        while (current != NULL) {
            Node* nextNode = current->next;
            current->next = previous;
            previous = current;
            current = nextNode;
        }

        head = previous;
    }

    void reverseRecursive() {
        head = reverseRecursiveHelper(head);
    }

    bool detectCycle() {
        Node* slow = head;
        Node* fast = head;

        while (fast != NULL && fast->next != NULL) {
            slow = slow->next;
            fast = fast->next->next;

            if (slow == fast)
                return true;
        }

        return false;
    }

    // Used only to demonstrate cycle detection.
    void createCycleForTesting() {
        if (head == NULL)
            return;

        Node* temp = head;
        while (temp->next != NULL)
            temp = temp->next;

        temp->next = head;
    }

    // Removes a cycle, if one exists.
    void removeCycle() {
        Node* slow = head;
        Node* fast = head;
        bool found = false;

        while (fast != NULL && fast->next != NULL) {
            slow = slow->next;
            fast = fast->next->next;

            if (slow == fast) {
                found = true;
                break;
            }
        }

        if (!found)
            return;

        slow = head;

        if (slow == fast) {
            while (fast->next != slow)
                fast = fast->next;
            fast->next = NULL;
            return;
        }

        while (slow->next != fast->next) {
            slow = slow->next;
            fast = fast->next;
        }

        fast->next = NULL;
    }

    // Combines two sorted lists into this list.
    void mergeSorted(SinglyList& secondList) {
        Node* first = head;
        Node* second = secondList.head;
        Node* mergedHead = NULL;
        Node* mergedTail = NULL;

        while (first != NULL && second != NULL) {
            Node* selected;

            if (first->data <= second->data) {
                selected = first;
                first = first->next;
            } else {
                selected = second;
                second = second->next;
            }

            selected->next = NULL;

            if (mergedHead == NULL) {
                mergedHead = selected;
                mergedTail = selected;
            } else {
                mergedTail->next = selected;
                mergedTail = selected;
            }
        }

        Node* remaining = (first != NULL) ? first : second;

        if (mergedHead == NULL)
            mergedHead = remaining;
        else
            mergedTail->next = remaining;

        head = mergedHead;
        secondList.head = NULL;
    }
};

// ---------------- DOUBLY LINKED LIST ----------------
// Uses sentinel (dummy) nodes at both ends.
class DoublyList {
private:
    struct Node {
        int data;
        Node* next;
        Node* previous;

        Node(int value) {
            data = value;
            next = NULL;
            previous = NULL;
        }
    };

    Node* frontSentinel;
    Node* backSentinel;

public:
    DoublyList() {
        frontSentinel = new Node(0);
        backSentinel = new Node(0);

        frontSentinel->next = backSentinel;
        backSentinel->previous = frontSentinel;
    }

    ~DoublyList() {
        Node* temp = frontSentinel;

        while (temp != NULL) {
            Node* nextNode = temp->next;
            delete temp;
            temp = nextNode;
        }
    }

    void insertAtHead(int value) {
        Node* newNode = new Node(value);
        Node* first = frontSentinel->next;

        newNode->next = first;
        newNode->previous = frontSentinel;
        frontSentinel->next = newNode;
        first->previous = newNode;
    }

    void insertAtTail(int value) {
        Node* newNode = new Node(value);
        Node* last = backSentinel->previous;

        newNode->next = backSentinel;
        newNode->previous = last;
        last->next = newNode;
        backSentinel->previous = newNode;
    }

    void insertAtPosition(int value, int position) {
        if (position <= 1) {
            insertAtHead(value);
            return;
        }

        Node* temp = frontSentinel->next;
        int currentPosition = 1;

        while (temp != backSentinel && currentPosition < position) {
            temp = temp->next;
            currentPosition++;
        }

        if (currentPosition != position || temp == backSentinel) {
            if (temp == backSentinel && currentPosition == position)
                insertAtTail(value);
            else
                cout << "Invalid position.\n";
            return;
        }

        Node* newNode = new Node(value);
        newNode->next = temp;
        newNode->previous = temp->previous;
        temp->previous->next = newNode;
        temp->previous = newNode;
    }

    void deleteByValue(int value) {
        Node* temp = frontSentinel->next;

        while (temp != backSentinel && temp->data != value)
            temp = temp->next;

        if (temp == backSentinel) {
            cout << "Value not found.\n";
            return;
        }

        temp->previous->next = temp->next;
        temp->next->previous = temp->previous;
        delete temp;
    }

    bool search(int value) {
        Node* temp = frontSentinel->next;

        while (temp != backSentinel) {
            if (temp->data == value)
                return true;
            temp = temp->next;
        }

        return false;
    }

    void displayForward() {
        Node* temp = frontSentinel->next;

        while (temp != backSentinel) {
            cout << temp->data << " <-> ";
            temp = temp->next;
        }

        cout << "NULL\n";
    }

    void displayBackward() {
        Node* temp = backSentinel->previous;

        while (temp != frontSentinel) {
            cout << temp->data << " <-> ";
            temp = temp->previous;
        }

        cout << "NULL\n";
    }
};

// ---------------- CIRCULAR LINKED LIST: MUSIC PLAYLIST ----------------
class MusicPlaylist {
private:
    struct Song {
        string name;
        Song* next;

        Song(string songName) {
            name = songName;
            next = NULL;
        }
    };

    Song* head;
    Song* current;

public:
    MusicPlaylist() {
        head = NULL;
        current = NULL;
    }

    ~MusicPlaylist() {
        if (head == NULL)
            return;

        Song* temp = head->next;

        while (temp != head) {
            Song* nextSong = temp->next;
            delete temp;
            temp = nextSong;
        }

        delete head;
    }

    void addSong(string name) {
        Song* newSong = new Song(name);

        if (head == NULL) {
            head = newSong;
            newSong->next = head;
            current = head;
            return;
        }

        Song* temp = head;
        while (temp->next != head)
            temp = temp->next;

        temp->next = newSong;
        newSong->next = head;
    }

    void playCurrentSong() {
        if (current == NULL) {
            cout << "Playlist is empty.\n";
            return;
        }

        cout << "Now playing: " << current->name << endl;
    }

    void nextSong() {
        if (current == NULL) {
            cout << "Playlist is empty.\n";
            return;
        }

        current = current->next;
        playCurrentSong();
    }

    void showPlaylist() {
        if (head == NULL) {
            cout << "Playlist is empty.\n";
            return;
        }

        Song* temp = head;

        cout << "Playlist: ";
        do {
            cout << temp->name << " -> ";
            temp = temp->next;
        } while (temp != head);

        cout << "(back to first song)\n";
    }
};

// ---------------- MAIN PROGRAM ----------------
int main() {
    cout << "========== LAB 4: LINKED LISTS ==========\n";

    // Task 1: Singly Linked List
    cout << "\n--- Singly Linked List ---\n";

    SinglyList list;
    list.insertAtHead(20);
    list.insertAtHead(10);
    list.insertAtTail(40);
    list.insertAtPosition(30, 3);

    cout << "After insertion: ";
    list.display();

    list.deleteByValue(20);
    cout << "After deleting 20: ";
    list.display();

    cout << "Search 30: ";
    cout << (list.search(30) ? "Found\n" : "Not found\n");

    list.reverseIterative();
    cout << "After iterative reverse: ";
    list.display();

    list.reverseRecursive();
    cout << "After recursive reverse: ";
    list.display();

    cout << "Cycle before creating one: ";
    cout << (list.detectCycle() ? "Detected\n" : "Not detected\n");

    list.createCycleForTesting();
    cout << "Cycle after creating one: ";
    cout << (list.detectCycle() ? "Detected\n" : "Not detected\n");
    list.removeCycle();

    // Task 2: Merge two sorted lists
    cout << "\n--- Merge Two Sorted Lists ---\n";

    SinglyList firstList;
    SinglyList secondList;

    firstList.insertAtTail(10);
    firstList.insertAtTail(30);
    firstList.insertAtTail(50);

    secondList.insertAtTail(20);
    secondList.insertAtTail(40);
    secondList.insertAtTail(60);

    cout << "First list: ";
    firstList.display();

    cout << "Second list: ";
    secondList.display();

    firstList.mergeSorted(secondList);

    cout << "Merged list: ";
    firstList.display();

    // Task 1: Doubly Linked List
    cout << "\n--- Doubly Linked List ---\n";

    DoublyList doublyList;
    doublyList.insertAtHead(20);
    doublyList.insertAtHead(10);
    doublyList.insertAtTail(40);
    doublyList.insertAtPosition(30, 3);

    cout << "Forward: ";
    doublyList.displayForward();

    cout << "Backward: ";
    doublyList.displayBackward();

    doublyList.deleteByValue(20);
    cout << "After deleting 20: ";
    doublyList.displayForward();

    cout << "Search 30: ";
    cout << (doublyList.search(30) ? "Found\n" : "Not found\n");

    // Task 3: Circular Music Playlist
    cout << "\n--- Circular Music Playlist ---\n";

    MusicPlaylist playlist;
    playlist.addSong("Song A");
    playlist.addSong("Song B");
    playlist.addSong("Song C");

    playlist.showPlaylist();
    playlist.playCurrentSong();
    playlist.nextSong();
    playlist.nextSong();
    playlist.nextSong();

    cout << "\nAll Lab 4 tasks completed.\n";

    return 0;
}
