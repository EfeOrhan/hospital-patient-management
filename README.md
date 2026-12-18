# Hospital Patient Management System

A console-based hospital patient management system written in C++, built as Project 2 for the **Data Structures and Algorithms** course.

Waiting patients are kept in a **circular queue** (FIFO), the patient currently in consultation is tracked separately, and completed consultations are stored in a **stack** (LIFO) so the last one can be undone.

## Features

| # | Menu option | What it does |
|---|-------------|--------------|
| 1 | Register Patient | Adds a new patient (ID, name, age) to the rear of the waiting queue |
| 2 | Call Next Patient | Moves the patient at the front of the queue into consultation |
| 3 | Complete Consultation | Pushes the active patient onto the completed stack |
| 4 | Undo Last Consultation | Pops the last completed patient and returns them to the rear of the queue |
| 5 | Display Waiting Patients | Lists the queue from front to rear |
| 6 | Display Completed Consultations | Lists the stack from top to bottom |
| 7 | Display Active Patient | Shows the patient currently in consultation |
| 0 | Exit | Quits the program |

## Implementation

- **Patient** is a simple struct with `id`, `name` and `age`.
- **Queue** is a circular array: `front` and `rear` advance with `(index + 1) % capacity`, so cells freed by `dequeue` are reused without shifting.
- **Stack** is an array with a `topIndex`.
- Both are plain (non-template) classes; their arrays are allocated with `new` in the constructor and released with `delete[]` in the destructor. Capacity is **5** for both.
- The patient in consultation is stored in a single `Patient active` variable with a `bool hasActive` flag.
- **Safe transfers:** before moving a patient, the destination is checked first and only then is the patient removed from the source. If an operation fails, nothing changes (e.g. undo checks that the queue is not full before popping from the stack).
- **Robust input:** input is read line by line with `getline`, so invalid input such as `abc` doesn't break `cin`. IDs must be positive integers, names a single word, and ages non-negative integers.

## Time Complexity

| Operation | Complexity | Explanation |
|-----------|------------|-------------|
| push | O(1) | element is written at the top index |
| pop | O(1) | top element is read and the top index decreases |
| enqueue | O(1) | `rear = (rear + 1) % capacity` |
| dequeue | O(1) | `front = (front + 1) % capacity`, no shifting needed |
| peek / isEmpty / isFull | O(1) | direct index or counter check |
| undo | O(1) | one `isFull` check, one pop and one enqueue |
| display (queue / stack) | O(n) | every stored patient is printed once |

## Build & Run

```bash
g++ -std=c++11 -Wall -o hospital hospital.cpp
./hospital
```

## Example

```
Enter your choice: 1
Enter Patient ID (positive integer): 101
Enter Name (one word): Ali
Enter Age (non-negative integer): 25
Patient registered: ID: 101 | Name: Ali | Age: 25

Enter your choice: 2
Now in consultation: ID: 101 | Name: Ali | Age: 25

Enter your choice: 3
Consultation completed: ID: 101 | Name: Ali | Age: 25

Enter your choice: 4
Undo: patient returned to the rear of the waiting queue: ID: 101 | Name: Ali | Age: 25
```

## Tested Scenarios

1. **Empty structures** – calling, completing, undoing and displaying with no data; invalid menu choices.
2. **FIFO and LIFO** – registering and serving patients in order, then undoing to verify stack order.
3. **Capacity and failed transfers** – invalid patient data, full queue, full stack (active patient is kept), and undo rejected when the queue is full.
4. **Queue reuse** – more enqueues/dequeues than the capacity so indices wrap around, and calling while a consultation is already active.

## Author

Efe Muhammed Orhan
