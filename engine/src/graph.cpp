// Owner: Fatima
#include "graph.h"
#include <iostream>

SimpleQueue::SimpleQueue() {
    head = 0;
}

void SimpleQueue::push(int value) {
    items.pushBack(value);
}

int SimpleQueue::pop() {
    int value = items[head];
    head++;
    return value;
}

bool SimpleQueue::isEmpty() const {
    return head >= items.size();
}

Graph::Graph(int nodes) {
    nodeCount = nodes;
    adj = new DynamicArray<int>[nodeCount];
}

Graph::~Graph() {
    delete[] adj;
}

void Graph::addEdge(int a, int b) {
    if (a < 0 || b < 0 || a >= nodeCount || b >= nodeCount) {
        return;
    }
    adj[a].pushBack(b);
    adj[b].pushBack(a);
}

int Graph::degree(int node) const {
    if (node < 0 || node >= nodeCount) {
        return 0;
    }
    return adj[node].size();
}

void Graph::bfs(int root, DynamicArray<int>& levels) const {
    levels.clear();
    for (int i = 0; i < nodeCount; i++) {
        levels.pushBack(-1);
    }
    if (root < 0 || root >= nodeCount) {
        return;
    }

    SimpleQueue queue;
    levels[root] = 0;
    queue.push(root);

    while (!queue.isEmpty()) {
        int current = queue.pop();
        for (int k = 0; k < adj[current].size(); k++) {
            int friendNode = adj[current][k];
            if (levels[friendNode] == -1) {
                levels[friendNode] = levels[current] + 1;
                queue.push(friendNode);
            }
        }
    }
}

void Graph::dfsVisit(int node, int component, DynamicArray<int>& comp) const {
    comp[node] = component;
    for (int k = 0; k < adj[node].size(); k++) {
        int friendNode = adj[node][k];
        if (comp[friendNode] == -1) {
            dfsVisit(friendNode, component, comp);
        }
    }
}

int Graph::findClusters(DynamicArray<int>& component) const {
    component.clear();
    for (int i = 0; i < nodeCount; i++) {
        component.pushBack(-1);
    }
    int clusters = 0;
    for (int i = 0; i < nodeCount; i++) {
        if (adj[i].size() > 0 && component[i] == -1) {
            dfsVisit(i, clusters, component);
            clusters++;
        }
    }
    return clusters;
}

void Graph::printClusters() const {
    DynamicArray<int> component;
    int clusters = findClusters(component);
    std::cout << "Clusters found: " << clusters << std::endl;
    for (int c = 0; c < clusters; c++) {
        int size = 0;
        for (int i = 0; i < nodeCount; i++) {
            if (component[i] == c) size++;
        }
        std::cout << "  Cluster " << c << " (" << size << " objects):";
        for (int i = 0; i < nodeCount; i++) {
            if (component[i] == c) std::cout << " " << i;
        }
        std::cout << std::endl;
    }
}
