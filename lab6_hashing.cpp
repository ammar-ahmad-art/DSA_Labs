#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>

using namespace std;

// Hash function for strings
int hashFunction(string key, int tableSize) {
    unsigned long long hashValue = 0;

    for (int i = 0; i < key.length(); i++) {
        hashValue = (hashValue * 31 + key[i]) % tableSize;
    }

    return hashValue;
}

// ---------------- SEPARATE CHAINING ----------------
class ChainingHashTable {
private:
    vector<string>* table;
    int tableSize;

public:
    ChainingHashTable(int size) {
        tableSize = size;
        table = new vector<string>[tableSize];
    }

    ~ChainingHashTable() {
        delete[] table;
    }

    void insert(string key) {
        int index = hashFunction(key, tableSize);
        table[index].push_back(key);
    }

    bool search(string key, int& probes) {
        int index = hashFunction(key, tableSize);
        probes = 0;

        for (int i = 0; i < table[index].size(); i++) {
            probes++;

            if (table[index][i] == key)
                return true;
        }

        return false;
    }

    void display() {
        for (int i = 0; i < tableSize; i++) {
            cout << i << ": ";

            for (int j = 0; j < table[i].size(); j++)
                cout << table[i][j] << " -> ";

            cout << "NULL\n";
        }
    }
};

// ---------------- LINEAR PROBING ----------------
class LinearProbingHashTable {
private:
    string* table;
    int* status;
    int tableSize;

    // status: 0 = empty, 1 = occupied, 2 = deleted (tombstone)

public:
    LinearProbingHashTable(int size) {
        tableSize = size;
        table = new string[tableSize];
        status = new int[tableSize];

        for (int i = 0; i < tableSize; i++)
            status[i] = 0;
    }

    ~LinearProbingHashTable() {
        delete[] table;
        delete[] status;
    }

    bool insert(string key) {
        int index = hashFunction(key, tableSize);
        int firstDeleted = -1;

        for (int i = 0; i < tableSize; i++) {
            int position = (index + i) % tableSize;

            if (status[position] == 1 && table[position] == key)
                return true;

            if (status[position] == 2 && firstDeleted == -1)
                firstDeleted = position;

            if (status[position] == 0) {
                if (firstDeleted != -1)
                    position = firstDeleted;

                table[position] = key;
                status[position] = 1;
                return true;
            }
        }

        if (firstDeleted != -1) {
            table[firstDeleted] = key;
            status[firstDeleted] = 1;
            return true;
        }

        return false;
    }

    bool search(string key, int& probes) {
        int index = hashFunction(key, tableSize);
        probes = 0;

        for (int i = 0; i < tableSize; i++) {
            int position = (index + i) % tableSize;
            probes++;

            if (status[position] == 0)
                return false;

            if (status[position] == 1 && table[position] == key)
                return true;
        }

        return false;
    }

    void remove(string key) {
        int index = hashFunction(key, tableSize);

        for (int i = 0; i < tableSize; i++) {
            int position = (index + i) % tableSize;

            if (status[position] == 0) {
                cout << "ID not found.\n";
                return;
            }

            if (status[position] == 1 && table[position] == key) {
                status[position] = 2; // Tombstone
                cout << "ID deleted.\n";
                return;
            }
        }

        cout << "ID not found.\n";
    }

    void display() {
        for (int i = 0; i < tableSize; i++) {
            cout << i << ": ";

            if (status[i] == 0)
                cout << "Empty";
            else if (status[i] == 2)
                cout << "Deleted";
            else
                cout << table[i];

            cout << endl;
        }
    }
};

// ---------------- HASH TABLE BENCHMARK ----------------
void benchmarkHashTables() {
    const int tableSize = 101; // Prime table size
    int itemCounts[3] = {50, 70, 90};
    double loadFactors[3] = {0.5, 0.7, 0.9};

    cout << "\n--- Hash Table Benchmark ---\n";
    cout << "Table size: " << tableSize << endl;
    cout << "Average successful-search probes\n\n";

    cout << "Load Factor\tChaining\tLinear Probing\n";

    for (int test = 0; test < 3; test++) {
        ChainingHashTable chaining(tableSize);
        LinearProbingHashTable linear(tableSize);

        vector<string> keys;

        for (int i = 0; i < itemCounts[test]; i++) {
            string key = "ID" + to_string(i + 1);
            keys.push_back(key);

            chaining.insert(key);
            linear.insert(key);
        }

        long long chainingProbes = 0;
        long long linearProbes = 0;

        for (int i = 0; i < keys.size(); i++) {
            int probes = 0;

            chaining.search(keys[i], probes);
            chainingProbes += probes;

            linear.search(keys[i], probes);
            linearProbes += probes;
        }

        double averageChaining =
            (double)chainingProbes / keys.size();

        double averageLinear =
            (double)linearProbes / keys.size();

        cout << loadFactors[test] << "\t\t"
             << averageChaining << "\t\t"
             << averageLinear << endl;
    }
}

// ---------------- STUDENT ID TO NAME ----------------
void studentHashTable() {
    cout << "\n--- Student ID Hash Table (Chaining) ---\n";

    ChainingHashTable students(11);

    students.insert("2023001-Ali");
    students.insert("2023002-Ahmed");
    students.insert("2023003-Sara");
    students.insert("2023004-Ayesha");
    students.insert("2023005-Hassan");

    cout << "Student records:\n";
    students.display();

    int probes;
    string id;

    cout << "\nEnter complete student ID and name to search: ";
    getline(cin, id);

    if (students.search(id, probes))
        cout << "Record found. Probes: " << probes << endl;
    else
        cout << "Record not found.\n";
}

// ---------------- WORD FREQUENCY ----------------
void wordFrequency() {
    cout << "\n--- Word Frequency Counter ---\n";
    cout << "Enter a line of text:\n";

    string text;
    getline(cin, text);

    unordered_map<string, int> frequency;
    string word = "";

    for (int i = 0; i <= text.length(); i++) {
        char ch = text[i];

        if (ch >= 'A' && ch <= 'Z')
            ch = ch + 32;

        if ((ch >= 'a' && ch <= 'z') ||
            (ch >= '0' && ch <= '9')) {
            word += ch;
        }
        else {
            if (word != "") {
                frequency[word]++;
                word = "";
            }
        }
    }

    // Find and display the top 10 words.
    string topWords[10];
    int topCounts[10] = {0};

    for (unordered_map<string, int>::iterator it = frequency.begin();
         it != frequency.end(); it++) {

        for (int i = 0; i < 10; i++) {
            if (it->second > topCounts[i]) {
                for (int j = 9; j > i; j--) {
                    topCounts[j] = topCounts[j - 1];
                    topWords[j] = topWords[j - 1];
                }

                topCounts[i] = it->second;
                topWords[i] = it->first;
                break;
            }
        }
    }

    cout << "\nTop 10 words:\n";

    for (int i = 0; i < 10; i++) {
        if (topCounts[i] > 0)
            cout << topWords[i] << " : " << topCounts[i] << endl;
    }
}

// ---------------- MAIN PROGRAM ----------------
int main() {
    int choice;

    do {
        cout << "\n========== LAB 6: HASHING ==========\n";
        cout << "1. Student ID hash table using chaining\n";
        cout << "2. Linear probing with deletion (tombstones)\n";
        cout << "3. Compare collision strategies at different load factors\n";
        cout << "4. Count word frequencies and show top 10\n";
        cout << "5. Explain prime table size\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";

        cin >> choice;
        cin.ignore();

        if (choice == 1) {
            studentHashTable();
        }
        else if (choice == 2) {
            LinearProbingHashTable table(11);
            int option;
            string id;

            do {
                cout << "\n1. Insert ID\n";
                cout << "2. Search ID\n";
                cout << "3. Delete ID\n";
                cout << "4. Display table\n";
                cout << "0. Back\n";
                cout << "Enter choice: ";

                cin >> option;
                cin.ignore();

                if (option == 1) {
                    cout << "Enter ID: ";
                    getline(cin, id);

                    if (table.insert(id))
                        cout << "ID inserted.\n";
                    else
                        cout << "Hash table is full.\n";
                }
                else if (option == 2) {
                    int probes;
                    cout << "Enter ID: ";
                    getline(cin, id);

                    if (table.search(id, probes))
                        cout << "ID found. Probes: " << probes << endl;
                    else
                        cout << "ID not found. Probes: " << probes << endl;
                }
                else if (option == 3) {
                    cout << "Enter ID to delete: ";
                    getline(cin, id);
                    table.remove(id);
                }
                else if (option == 4) {
                    table.display();
                }

            } while (option != 0);
        }
        else if (choice == 3) {
            benchmarkHashTables();
        }
        else if (choice == 4) {
            wordFrequency();
        }
        else if (choice == 5) {
            cout << "\nA prime table size helps distribute keys more evenly.\n";
            cout << "It reduces repeated patterns in hash positions and can\n";
            cout << "help reduce collisions when using modulo hashing.\n";
        }

    } while (choice != 0);

    cout << "Program ended.\n";
    return 0;
}
