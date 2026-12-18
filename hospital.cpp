// Project 2 - Hospital Patient Management System

#include <iostream>
#include <string>
#include <sstream>
#include <limits>

using namespace std;

const int QUEUE_CAPACITY = 5;
const int STACK_CAPACITY = 5;

struct Patient {
    int id;
    string name;
    int age;
};

void printPatient(const Patient& p) {
    cout << "ID: " << p.id << " | Name: " << p.name << " | Age: " << p.age;
}

// circular queue for waiting patients
class Queue {
private:
    Patient* data;
    int capacity;
    int frontIndex;
    int rearIndex;
    int count;

public:
    Queue(int cap) {
        capacity = cap;
        data = new Patient[capacity];
        frontIndex = 0;
        rearIndex = -1;
        count = 0;
    }

    ~Queue() {
        delete[] data;
    }

    bool isEmpty() const { return count == 0; }
    bool isFull() const { return count == capacity; }
    int size() const { return count; }

    bool enqueue(const Patient& p) {
        if (isFull()) return false;
        rearIndex = (rearIndex + 1) % capacity; // goes back to 0 at the end
        data[rearIndex] = p;
        count++;
        return true;
    }

    bool dequeue(Patient& out) {
        if (isEmpty()) return false;
        out = data[frontIndex];
        frontIndex = (frontIndex + 1) % capacity;
        count--;
        return true;
    }

    bool peek(Patient& out) const {
        if (isEmpty()) return false;
        out = data[frontIndex];
        return true;
    }

    void display() const {
        if (isEmpty()) {
            cout << "  (waiting queue is empty)" << endl;
            return;
        }
        for (int i = 0; i < count; i++) {
            int idx = (frontIndex + i) % capacity;
            cout << "  " << (i + 1) << ". ";
            printPatient(data[idx]);
            if (i == 0) cout << "   <- front";
            if (i == count - 1) cout << "   <- rear";
            cout << endl;
        }
    }
};

// stack for completed consultations
class Stack {
private:
    Patient* data;
    int capacity;
    int topIndex;

public:
    Stack(int cap) {
        capacity = cap;
        data = new Patient[capacity];
        topIndex = -1;
    }

    ~Stack() {
        delete[] data;
    }

    bool isEmpty() const { return topIndex == -1; }
    bool isFull() const { return topIndex == capacity - 1; }
    int size() const { return topIndex + 1; }

    bool push(const Patient& p) {
        if (isFull()) return false;
        data[++topIndex] = p;
        return true;
    }

    bool pop(Patient& out) {
        if (isEmpty()) return false;
        out = data[topIndex--];
        return true;
    }

    bool peek(Patient& out) const {
        if (isEmpty()) return false;
        out = data[topIndex];
        return true;
    }

    void display() const {
        if (isEmpty()) {
            cout << "  (completed stack is empty)" << endl;
            return;
        }
        for (int i = topIndex; i >= 0; i--) {
            cout << "  " << (topIndex - i + 1) << ". ";
            printPatient(data[i]);
            if (i == topIndex) cout << "   <- top";
            if (i == 0) cout << "   <- bottom";
            cout << endl;
        }
    }
};

// input functions
// I read whole lines so wrong input like "abc" doesn't break cin
bool inputEnded = false;

bool readLine(const string& prompt, string& line) {
    cout << prompt;
    if (!getline(cin, line)) {
        inputEnded = true;
        return false;
    }
    return true;
}

bool parseInt(const string& line, int& value) {
    stringstream ss(line);
    long long tmp;
    if (!(ss >> tmp)) return false;
    string rest;
    if (ss >> rest) return false; // extra things after the number
    if (tmp < numeric_limits<int>::min() || tmp > numeric_limits<int>::max()) return false;
    value = (int)tmp;
    return true;
}

bool parseName(const string& line, string& name) {
    stringstream ss(line);
    if (!(ss >> name)) return false;
    string rest;
    if (ss >> rest) return false; // name has to be one word
    return true;
}

class Hospital {
private:
    Queue waiting;
    Stack completed;
    Patient active;
    bool hasActive;

public:
    Hospital() : waiting(QUEUE_CAPACITY), completed(STACK_CAPACITY), hasActive(false) {}

    void registerPatient() {
        if (waiting.isFull()) {
            cout << "ERROR: Waiting queue is full (capacity " << QUEUE_CAPACITY
                 << "). Registration rejected." << endl;
            return;
        }

        string line;
        Patient p;

        if (!readLine("Enter Patient ID (positive integer): ", line)) return;
        if (!parseInt(line, p.id) || p.id <= 0) {
            cout << "ERROR: Invalid Patient ID. It must be a positive integer." << endl;
            return;
        }

        if (!readLine("Enter Name (one word): ", line)) return;
        if (!parseName(line, p.name)) {
            cout << "ERROR: Invalid name. Please enter exactly one word." << endl;
            return;
        }

        if (!readLine("Enter Age (non-negative integer): ", line)) return;
        if (!parseInt(line, p.age) || p.age < 0) {
            cout << "ERROR: Invalid age. It must be a non-negative integer." << endl;
            return;
        }

        waiting.enqueue(p);
        cout << "Patient registered: ";
        printPatient(p);
        cout << endl;
    }

    void callNext() {
        if (hasActive) {
            cout << "ERROR: A consultation is already active (";
            printPatient(active);
            cout << "). Complete it first." << endl;
            return;
        }
        if (waiting.isEmpty()) {
            cout << "ERROR: No waiting patients. Waiting queue is empty." << endl;
            return;
        }
        waiting.dequeue(active);
        hasActive = true;
        cout << "Now in consultation: ";
        printPatient(active);
        cout << endl;
    }

    void completeConsultation() {
        if (!hasActive) {
            cout << "ERROR: No active consultation to complete." << endl;
            return;
        }
        if (completed.isFull()) {
            cout << "ERROR: Completed-consultation stack is full (capacity " << STACK_CAPACITY
                 << "). Active patient kept unchanged." << endl;
            return;
        }
        completed.push(active);
        hasActive = false;
        cout << "Consultation completed: ";
        printPatient(active);
        cout << endl;
    }

    void undoLast() {
        if (completed.isEmpty()) {
            cout << "ERROR: No completed consultation to undo. Stack is empty." << endl;
            return;
        }
        // check the queue first, otherwise the patient would be lost after pop
        if (waiting.isFull()) {
            cout << "ERROR: Waiting queue is full. Undo rejected; nothing changed." << endl;
            return;
        }
        Patient p;
        completed.pop(p);
        waiting.enqueue(p);
        cout << "Undo: patient returned to the rear of the waiting queue: ";
        printPatient(p);
        cout << endl;
    }

    void displayWaiting() const {
        cout << "Waiting patients (front -> rear) [" << waiting.size() << "/" << QUEUE_CAPACITY << "]:" << endl;
        waiting.display();
    }

    void displayCompleted() const {
        cout << "Completed consultations (top -> bottom) [" << completed.size() << "/" << STACK_CAPACITY << "]:" << endl;
        completed.display();
    }

    void displayActive() const {
        if (hasActive) {
            cout << "Active patient: ";
            printPatient(active);
            cout << endl;
        } else {
            cout << "No consultation is active." << endl;
        }
    }
};

void printMenu() {
    cout << endl;
    cout << "===== Hospital Patient Management =====" << endl;
    cout << "1. Register Patient" << endl;
    cout << "2. Call Next Patient" << endl;
    cout << "3. Complete Consultation" << endl;
    cout << "4. Undo Last Consultation" << endl;
    cout << "5. Display Waiting Patients" << endl;
    cout << "6. Display Completed Consultations" << endl;
    cout << "7. Display Active Patient" << endl;
    cout << "0. Exit" << endl;
}

int main() {
    Hospital hospital;
    string line;
    int choice;

    while (true) {
        printMenu();
        if (!readLine("Enter your choice: ", line)) break;

        if (!parseInt(line, choice)) {
            cout << "ERROR: Invalid menu choice. Please enter a number between 0 and 7." << endl;
            continue;
        }

        switch (choice) {
            case 1: hospital.registerPatient(); break;
            case 2: hospital.callNext(); break;
            case 3: hospital.completeConsultation(); break;
            case 4: hospital.undoLast(); break;
            case 5: hospital.displayWaiting(); break;
            case 6: hospital.displayCompleted(); break;
            case 7: hospital.displayActive(); break;
            case 0:
                cout << "Exiting program. Goodbye!" << endl;
                return 0;
            default:
                cout << "ERROR: Invalid menu choice. Please enter a number between 0 and 7." << endl;
        }
        if (inputEnded) break;
    }

    return 0;
}
