
#ifndef MODUL4_H
#define MODUL4_H

#include <vector>
#include <utility>

using namespace std;

class Graph {
private:
    int V;
    vector<vector<pair<int, int>>> adj;

public:
    Graph(int vertices);

    void addEdge(int u, int v, int weight);

    vector<int> BFS(int start);

    vector<int> DFS(int start);

    int dijkstra(int start, int target, vector<int>& path);
};

#endif
