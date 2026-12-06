# Discrete Structures Semester Project (Fall 2026)

A C++ implementation of Propositional Logic and Graph Theory algorithms developed for the Discrete Structures course (Section BCS-3F)[cite: 7].

## Features

* **Question 1 — Propositional Logic**
  * **Part (a) Equation Simplifier:** Parses and validates logical expressions (`¬`, `∧`, `∨`, `→`, `↔`), applies 13 equivalence laws step-by-step, and verifies equivalence via truth tables.
  * **Part (b) Rules of Inference Validator:** Tests argument validity across 9 inference rules using truth tables, marking critical rows or reporting counterexamples.
* **Question 2 — Graph Theory (Menu-Driven)**
  * **Part (a) Bipartite Check & Repair:** Detects bipartiteness via BFS 2-coloring, identifies odd cycles, and subdivides edges to make non-bipartite graphs bipartite.
  * **Part (b) Hamiltonian Modification:** Uses backtracking to find Hamiltonian paths/circuits and adds bipartite-preserving edges to form a circuit.
  * **Part (c) Kruskal's MST:** Connects disconnected components, assigns edge weights, and computes the Minimum Spanning Tree using Union-Find[cite: 7].

## Build & Run

Compile any `.cpp` source file with a standard C++ compiler:

```bash
g++ -std=c++17 "q1 part a.cpp" -o q1_part_a && ./q1_part_a
