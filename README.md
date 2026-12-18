# student-management-system-avl
Student Record Management System built in C++ using a self-balancing AVL Tree (DSA project), with file persistence and a web dashboard (HTML/CSS/JS) styled for Air University.
# Student Management System (AVL Tree)

A Data Structures & Algorithms (DSA) project developed at **Air University**.
The system manages student records using a **self-balancing AVL Tree** in C++,
ensuring fast insertion, deletion, and searching in **O(log n)** time.
A companion **web dashboard** (HTML, CSS, JavaScript) mirrors every operation
of the console program with a modern interface.

---

## Features

| # | Operation | Description |
|---|-----------|-------------|
| 1 | Insert Student | Add a record (name, roll no, department, CGPA) with duplicate-roll-no protection |
| 2 | Delete Student | Remove a record with confirmation prompt |
| 3 | Search Student | Find a student by roll number |
| 4 | Update Student | Edit an existing record (including roll no) |
| 5 | Display All | In-order traversal (sorted by roll no) |
| 6 | Search by Name | Find all students matching a name |
| 7 | Search by Department | List all students in a department |
| 8 | Average CGPA | Calculate the mean CGPA of all students |
| 9 | Highest / Lowest CGPA | Show top and bottom performers |
| 10 | Passed / Failed | Pass threshold is CGPA >= 2.0 |
| 11 | Total Students | Count of all records |
| 12 | Min / Max Roll No | Smallest and largest roll numbers |
| 13 | Department Statistics | Department-wise listing |
| 14 | Delete All | Clear every record |
| 15 | Exit | Saves data and quits |

Data is **saved automatically** to `students.txt` and reloaded on startup.

---

## Data Structure Used: AVL Tree

- Each node stores: `name`, `rollno`, `department`, `cgpa`, `height`, and left/right child pointers.
- The tree is keyed by **roll number**.
- After every insertion and deletion, the tree rebalances itself using
  rotations: **LL, RR, LR, RL**.
- Balance factor is kept within **{-1, 0, 1}**.

| Operation | Time Complexity |
|-----------|-----------------|
| Insert | O(log n) |
| Delete | O(log n) |
| Search by Roll No | O(log n) |
| Min / Max | O(log n) |
| Display (in-order) | O(n) |
| Search by Name / Dept | O(n) |

---

## Project Structure

```
student-management-system-avl/
├── main.cpp          # C++ console application (AVL tree)
├── students.txt      # Auto-generated data file
└── web/
    ├── index.html    # Dashboard UI
    ├── styles.css    # Styling
    ├── app.js        # Dashboard logic (JavaScript)
    └── au-logo.png   # Air University logo
```

---

## How to Run

### C++ Console Application
```bash
g++ main.cpp -o student_system
./student_system        # Linux / macOS
student_system.exe      # Windows
```

### Web Dashboard
1. Open `web/index.html` in Chrome or Edge.
2. Use the sidebar to access all operations.

> The web version stores data in the browser's Local Storage and uses
> Chart.js (loaded via CDN) for the charts.

---

## Input Validation

- Roll number must be non-negative and unique.
- CGPA must be between 0.0 and 4.0.
- Deletion requires user confirmation.

---

## Concepts Demonstrated

- AVL Tree (self-balancing BST) with all four rotations
- Recursion (traversals, search, insert, delete)
- Classes, encapsulation, and friend classes
- File handling (`ifstream` / `ofstream`)
- Dynamic memory management
- Tree traversals: in-order, pre-order, post-order

---

## Author

**Anum Ibrahim**
BS Artificial Intelligence / Computer Science, Air University
Course: Data Structures and Algorithms

---

## License

This project is for educational purposes. Licensed under the MIT License.
