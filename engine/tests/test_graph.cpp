#include <iostream>
#include "graph.h"

int main() {
    // Nodes 0 to 8. Edges: 1-2, 2-3, 3-4, 5-6. Nodes 7 and 8 have no friends.
    Graph g(9);
    g.addEdge(1, 2);
    g.addEdge(2, 3);
    g.addEdge(3, 4);
    g.addEdge(5, 6);

    if (g.degree(2) == 2 && g.degree(1) == 1 && g.degree(7) == 0) std::cout << "PASS: degrees" << std::endl;
    else std::cout << "FAIL: degrees" << std::endl;

    DynamicArray<int> levels;
    g.bfs(1, levels);
    if (levels[1] == 0 && levels[2] == 1 && levels[3] == 2 && levels[4] == 3) std::cout << "PASS: BFS levels 0, 1, 2, 3" << std::endl;
    else std::cout << "FAIL: BFS levels 0, 1, 2, 3" << std::endl;
    if (levels[5] == -1 && levels[7] == -1 && levels[0] == -1) std::cout << "PASS: BFS does not reach other clusters" << std::endl;
    else std::cout << "FAIL: BFS does not reach other clusters" << std::endl;

    g.bfs(6, levels);
    if (levels[6] == 0 && levels[5] == 1 && levels[1] == -1) std::cout << "PASS: BFS from another root" << std::endl;
    else std::cout << "FAIL: BFS from another root" << std::endl;

    g.bfs(99, levels);
    bool nothing = true;
    for (int i = 0; i < levels.size(); i++) {
        if (levels[i] != -1) nothing = false;
    }
    if (nothing) std::cout << "PASS: BFS from a node that does not exist reaches nothing" << std::endl;
    else std::cout << "FAIL: BFS from a node that does not exist reaches nothing" << std::endl;

    DynamicArray<int> comp;
    int clusters = g.findClusters(comp);
    if (clusters == 2) std::cout << "PASS: 2 clusters" << std::endl;
    else std::cout << "FAIL: 2 clusters: " << clusters << std::endl;
    if (comp[1] == comp[2] && comp[2] == comp[3] && comp[3] == comp[4] && comp[5] == comp[6] && comp[1] != comp[5])
        std::cout << "PASS: nodes are in the right clusters" << std::endl;
    else std::cout << "FAIL: nodes are in the right clusters" << std::endl;
    if (comp[7] == -1 && comp[0] == -1) std::cout << "PASS: nodes with no friends have no cluster" << std::endl;
    else std::cout << "FAIL: nodes with no friends have no cluster" << std::endl;

    // A cycle must not make BFS or DFS loop for ever.
    Graph ring(4);
    ring.addEdge(0, 1);
    ring.addEdge(1, 2);
    ring.addEdge(2, 3);
    ring.addEdge(3, 0);
    DynamicArray<int> ringLevels;
    ring.bfs(0, ringLevels);
    DynamicArray<int> ringComp;
    if (ringLevels[2] == 2 && ring.findClusters(ringComp) == 1) std::cout << "PASS: a cycle is handled" << std::endl;
    else std::cout << "FAIL: a cycle is handled" << std::endl;

    // Same pair twice (two events) is fine.
    Graph twice(3);
    twice.addEdge(1, 2);
    twice.addEdge(1, 2);
    DynamicArray<int> twiceLevels;
    twice.bfs(1, twiceLevels);
    if (twiceLevels[2] == 1) std::cout << "PASS: the same pair twice is fine" << std::endl;
    else std::cout << "FAIL: the same pair twice is fine" << std::endl;

    // The queue
    SimpleQueue q;
    q.push(5);
    q.push(6);
    if (!q.isEmpty() && q.pop() == 5 && q.pop() == 6 && q.isEmpty()) std::cout << "PASS: queue gives items in the order they went in" << std::endl;
    else std::cout << "FAIL: queue gives items in the order they went in" << std::endl;

    return 0;
}
