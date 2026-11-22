// Owner: Fatima
// Graph: "a map of friends". Each object is a person.
// If two objects had a close approach, they are friends (an edge).
#pragma once
#include "dynamic_array.h"

// A line of people waiting. Items go in at the back and come out at the front.
class SimpleQueue {
private:
    DynamicArray<int> items;
    int head;

public:
    SimpleQueue();
    void push(int value);
    int pop();
    bool isEmpty() const;
};

class Graph {
private:
    int nodeCount;
    DynamicArray<int>* adj;     // adjacency lists: the friends of each node

    Graph(const Graph&);
    Graph& operator=(const Graph&);
    void dfsVisit(int node, int component, DynamicArray<int>& comp) const;

public:
    Graph(int nodes);
    ~Graph();

    void addEdge(int a, int b);
    int degree(int node) const;

    // BFS from 'root'. levels[i] = number of hops from the root (-1 = not reached).
    void bfs(int root, DynamicArray<int>& levels) const;

    // DFS: gives every connected node a cluster number. Returns the number of clusters.
    // Nodes with no friends get -1.
    int findClusters(DynamicArray<int>& component) const;

    void printClusters() const;
};
