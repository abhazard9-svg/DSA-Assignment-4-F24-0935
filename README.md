# Data Structures and Algorithms — Assignment 4
**University/City Information and Navigation System (C++)**

## Student Details
* **Name:** Abdullah Nasar
* **Roll Number:** F24-0935
* **Section:** Data Science A
* **Course:** Data Structures and Algorithms
* **Assignment:** Assignment 4 — Implementation of Hashing, Trees and Graph Algorithms
* **Department:** Department of Information Technology, University of Haripur

---

## Project Description
This project is a menu-driven C++ application simulating a real-world **University/City Information and Navigation System** for Haripur, KPK. All core data structures and algorithms are implemented completely from scratch without using built-in STL containers (`std::unordered_map`, `std::map`, `std::set`, `std::priority_queue`, `std::queue`, or `std::list`).

### Personalized Parameters (`Roll No: F24-0935`)
* **RR (Last two digits):** `35` (`T = 3`, `U = 5`)
* **Hash Table Size (`m`):** `11` (`11 + (35 mod 5)`)
* **Hash Function:** `h(key) = (ASCII Sum(key) + 35) mod 11`
* **BST Keys (`i = 0..9`):** `35, 48, 61, 74, 87, 0, 13, 26, 39, 52`
* **Graph Start Vertex:** `0` (`University of Haripur`)
* **Graph Destination Vertex:** `3` (`Khalabat Township`)

---

## Implemented Data Structures & Operations

1. **Part 1 — Hash Tables (`ChainingHashTable` & `LinearProbingHashTable`)**
   * Custom hash function using ASCII character summation.
   * **Separate Chaining:** Linked-list collision resolution supporting `insert()`, `search()`, `remove()`, `display()`, and load factor calculation.
   * **Linear Probing:** Open-addressing array implementation tracking probe counts and primary clustering.

2. **Part 2 — Binary Search Tree (`BST`)**
   * Pointer-based dynamic BST supporting `insert()`, `search()`, `deleteNode()` (using inorder successor replacement), `inorder()`, `preorder()`, `postorder()`, `height()`, `findMin()`, and `findMax()`.

3. **Part 3 — Weighted Undirected Graph (`CityGraph`)**
   * Adjacency-list representation of 7 Haripur locations connected by 11 weighted road edges (measured via Google Maps in Driving Mode).
   * **BFS (Breadth-First Search)** and **DFS (Depth-First Search)** visiting neighboring vertices in alphabetical order of their location names.

4. **Part 4 — Dijkstra's Shortest-Path Algorithm & Binary Min-Heap (`MinHeap`)**
   * Custom array-based binary min-heap supporting `insert()`, `extractMin()`, and `display()` with vertex-index tie-breaking.
   * Lazy-insertion Dijkstra shortest-path routing with predecessor path reconstruction and heap state logging.

5. **Part 5 — Topological Sorting & Cycle Detection**
   * Directed Acyclic Graph (DAG) of 6 academic courses with prerequisite edges.
   * **Kahn's Algorithm** implemented using a custom array-based queue for indegree processing and cycle detection.

---

## Repository Structure
```text
DSA-Assignment-4-F24-0935/
├── README.md
├── Source_Code/
│   └── Assignment4.cpp
├── Screenshots/
│   ├── Part1_Hashing/
│   ├── Part2_BST/
│   ├── Part3_Graph_BFS_DFS/
│   ├── Part4_Dijkstra_MinHeap/
│   ├── Part5_Topological_Sort/
│   └── Google_Maps_Evidence/
└── Report/
    └── Assignment4_Report.pdf
```

---

## Compilation and Running Instructions

### Using `g++` (Terminal / Command Prompt / MinGW)
1. Navigate to the `Source_Code` directory:
   ```bash
   cd Source_Code
   ```
2. Compile the program:
   ```bash
   g++ -std=c++11 Assignment4.cpp -o Assignment4
   ```
3. Run the executable:
   * **Windows:**
     ```bash
     Assignment4.exe
     ```
   * **Linux / macOS:**
     ```bash
     ./Assignment4
     ```
4. Select options `1` through `5` from the interactive console menu to execute each part.
