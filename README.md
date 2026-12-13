# Algorithms Assignment 2

The program reads a weighted campus graph from standard input. It prints a minimum spanning tree using Prim and a shortest route between two buildings using Dijkstra.

## Team members

- Omar Kadan
- Sleman Qtawe
- Malka Agbaria

## Build and run

Compiler used for verification is MSYS2 UCRT64 `g++` 15.2.0 with C++17. Run these commands from the project folder in Windows Command Prompt.

```cmd
g++ -std=c++17 -Wall -Wextra main.cpp Algorithms.cpp -o campus.exe
g++ -std=c++17 -Wall -Wextra tests.cpp Algorithms.cpp -o tests.exe
campus.exe < testdata\sample.in
tests.exe
```

`testdata/sample.out` shows the expected sample output. The test program uses the included doctest 2.4.11 header.

## Representation and tests

Both algorithms build adjacency lists from the original edge list. Each undirected edge appears in the lists of both endpoints. The priority queue selects a smaller edge weight for Prim or a smaller tentative distance for Dijkstra. Equal queue keys use the smaller building ID first.

The tests check the tree and route structure separately from optimal weights. An independent checker enumerates simple paths in small graphs and compares their minimum weights with Dijkstra's result.
