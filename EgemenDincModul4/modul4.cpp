
#include "modul4.h"

#include <iostream>
#include <queue>
#include <stack>
#include <limits>
#include <algorithm>

using namespace std;

// Graf oluşturma
Graph::Graph(int vertices) {
    V = vertices;
    adj.resize(V);
}

// İki düğüm arasında bağlantı oluşturma
void Graph::addEdge(int u, int v, int weight) {
    if (u < 0 || u >= V || v < 0 || v >= V) {
        return;
    }

    adj[u].push_back({v, weight});
    adj[v].push_back({u, weight});
}

// BFS - Genişlik Öncelikli Arama
vector<int> Graph::BFS(int start) {
    vector<int> result;

    if (start < 0 || start >= V) {
        return result;
    }

    vector<bool> visited(V, false);
    queue<int> q;

    visited[start] = true;
    q.push(start);

    while (!q.empty()) {
        int current = q.front();
        q.pop();

        result.push_back(current);

        for (auto edge : adj[current]) {
            int next = edge.first;

            if (!visited[next]) {
                visited[next] = true;
                q.push(next);
            }
        }
    }

    return result;
}

// DFS - Derinlik Öncelikli Arama
vector<int> Graph::DFS(int start) {
    vector<int> result;

    if (start < 0 || start >= V) {
        return result;
    }

    vector<bool> visited(V, false);
    stack<int> s;

    s.push(start);

    while (!s.empty()) {
        int current = s.top();
        s.pop();

        if (visited[current]) {
            continue;
        }

        visited[current] = true;
        result.push_back(current);

        for (auto it = adj[current].rbegin();
             it != adj[current].rend(); ++it) {

            int next = it->first;

            if (!visited[next]) {
                s.push(next);
            }
        }
    }

    return result;
}

// Dijkstra - En kısa yol algoritması
int Graph::dijkstra(int start, int target, vector<int>& path) {
    path.clear();

    if (start < 0 || start >= V ||
        target < 0 || target >= V) {
        return -1;
    }

    const int INF = numeric_limits<int>::max();

    vector<int> dist(V, INF);
    vector<int> parent(V, -1);

    priority_queue<
        pair<int, int>,
        vector<pair<int, int>>,
        greater<pair<int, int>>
    > pq;

    dist[start] = 0;
    pq.push({0, start});

    while (!pq.empty()) {
        int currentDist = pq.top().first;
        int current = pq.top().second;
        pq.pop();

        if (currentDist > dist[current]) {
            continue;
        }

        if (current == target) {
            break;
        }

        for (auto edge : adj[current]) {
            int next = edge.first;
            int weight = edge.second;

            if (currentDist + weight < dist[next]) {
                dist[next] = currentDist + weight;
                parent[next] = current;

                pq.push({dist[next], next});
            }
        }
    }

    if (dist[target] == INF) {
        return -1;
    }

    // En kısa yolun oluşturulması
    for (int current = target;
         current != -1;
         current = parent[current]) {
        path.push_back(current);
    }

    reverse(path.begin(), path.end());

    return dist[target];
}

