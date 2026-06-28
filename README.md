# Rubic-s-Cube-Solver# 🧩 Rubik's Cube Solver (C++)

A C++ implementation of a **3×3 Rubik's Cube Solver** that simulates cube operations and solves scrambled cube configurations using graph search algorithms. The project is built with an object-oriented approach and demonstrates concepts such as data structures, search algorithms, and state-space exploration.

---

## 📌 Features

- Simulates a standard 3×3 Rubik's Cube
- Implements cube rotations for all faces
- Uses a 3D Array for cube representation
- Solves the cube using:
  - Breadth-First Search (BFS)
  - Depth-First Search (DFS)
- Tracks and displays the sequence of moves
- Prints cube state before and after solving
- Modular and extensible code structure

---

## 🛠️ Tech Stack

- **Language:** C++
- **Concepts Used:**
  - Object-Oriented Programming (OOP)
  - Data Structures
  - Graph Traversal
  - BFS
  - DFS
  - STL (Vector, Queue, Stack, Unordered Map)

---

## 📂 Project Structure

```
Rubic-s-Cube-Solver/
│
├── Main.cpp
│
├── Model/
│   ├── GenericRubiksCube.h
│   ├── RubiksCube3dArray.h
│   └── RubiksCube3dArray.cpp
│
├── Solver/
│   ├── BFSSolver.h
│   ├── BFSSolver.cpp
│   ├── DFSSolver.h
│   └── DFSSolver.cpp
│
└── README.md
```

---

## 🚀 How It Works

1. Creates a solved Rubik's Cube.
2. Applies a scramble sequence.
3. Stores the cube using a 3D Array representation.
4. Generates all valid cube moves.
5. Searches for a solution using BFS or DFS.
6. Prints the move sequence required to solve the cube.

---

## 🔍 Algorithms Used

### Breadth-First Search (BFS)

- Explores cube states level by level.
- Guarantees the shortest solution.
- Best suited for small search depths.

### Depth-First Search (DFS)

- Explores one branch completely before backtracking.
- Uses less memory than BFS.
- May not produce the shortest solution.

---

## 💻 Installation & Execution

### Clone the repository

```bash
git clone https://github.com/shreya2717/Rubic-s-Cube-Solver.git
```

### Navigate to the project

```bash
cd Rubic-s-Cube-Solver
```

### Compile

```bash
g++ Main.cpp -o cube
```

### Run

```bash
./cube
```

---

## 📸 Sample Output

```
Initial Cube

(Displays solved cube)

Scrambling Cube...

Moves:
R U F L D'

Solving...

Solution Found!

Moves:
D L' F' U' R'

Cube Solved Successfully!
```

---

## 📚 Concepts Demonstrated

- Object-Oriented Programming
- State Space Representation
- Search Algorithms
- Graph Traversal
- Hashing
- Queue and Stack
- STL Containers
- Algorithm Design

---

## 🎯 Future Enhancements

- A* Search Algorithm
- Kociemba Two-Phase Algorithm
- Pattern Database Heuristics
- Interactive User Input
- Random Scramble Generator
- Graphical User Interface (GUI)
- Performance Analysis and Benchmarking
- Support for 2×2 and 4×4 Cubes

---

## 👩‍💻 Author

**Shreya Bhattacharya**

Electronics & Communication Engineering

**Skills:** C++, Data Structures & Algorithms, Embedded Systems, IoT

GitHub: https://github.com/shreya2717

---

## ⭐ Acknowledgements

This project was developed to strengthen my understanding of:

- Advanced C++ Programming
- Object-Oriented Design
- Graph Search Algorithms
- State-Space Search Problems
- Data Structures and Algorithm Optimization

If you found this project useful, consider giving it a ⭐ on GitHub!
