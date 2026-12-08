#ifndef GRAPH_H
#define GRAPH_H
// ============================================================
//  Graph.h - Hotel facilities and connected services
//  Undirected graph, ADJACENCY LIST representation
//  BFS (shortest path in number of hops) and DFS traversal
// ============================================================
#include <iostream>
#include <string>
#include "Utils.h"

class FacilityGraph {
private:
    struct AdjNode {
        int to;
        AdjNode* next;
        AdjNode(int t, AdjNode* n) : to(t), next(n) {}
    };
    std::string* names;
    AdjNode** adj;
    int n;
    int capacity;

    void grow() {
        int newCap = capacity * 2;
        std::string* nn = new std::string[newCap];
        AdjNode** na = new AdjNode*[newCap];
        for (int i = 0; i < newCap; ++i) na[i] = nullptr;
        for (int i = 0; i < n; ++i) { nn[i] = names[i]; na[i] = adj[i]; }
        delete[] names; delete[] adj;
        names = nn; adj = na; capacity = newCap;
    }
    bool hasEdge(int a, int b) const {
        for (AdjNode* e = adj[a]; e; e = e->next) if (e->to == b) return true;
        return false;
    }
    static bool removeDirected(AdjNode*& list, int target) {
        AdjNode* prev = nullptr; AdjNode* cur = list;
        while (cur && cur->to != target) { prev = cur; cur = cur->next; }
        if (!cur) return false;
        if (prev) prev->next = cur->next; else list = cur->next;
        delete cur;
        return true;
    }
    void dfsVisit(int u, bool* visited) const {
        visited[u] = true;
        std::cout << names[u] << "  ";
        for (AdjNode* e = adj[u]; e; e = e->next)
            if (!visited[e->to]) dfsVisit(e->to, visited);
    }
public:
    FacilityGraph() : n(0), capacity(8) {
        names = new std::string[capacity];
        adj = new AdjNode*[capacity];
        for (int i = 0; i < capacity; ++i) adj[i] = nullptr;
    }
    ~FacilityGraph() {
        for (int i = 0; i < n; ++i) {
            AdjNode* c = adj[i];
            while (c) { AdjNode* t = c; c = c->next; delete t; }
        }
        delete[] names; delete[] adj;
    }
    FacilityGraph(const FacilityGraph&) = delete;
    FacilityGraph& operator=(const FacilityGraph&) = delete;

    int indexOf(const std::string& name) const {
        std::string key = toLower(name);
        for (int i = 0; i < n; ++i) if (toLower(names[i]) == key) return i;
        return -1;
    }

    int addVertex(const std::string& name) {
        if (indexOf(name) != -1) return -1;           // already exists
        if (n == capacity) grow();
        names[n] = name; adj[n] = nullptr;
        return n++;
    }

    bool addEdge(int a, int b) {
        if (a < 0 || b < 0 || a >= n || b >= n || a == b) return false;
        if (hasEdge(a, b)) return false;
        adj[a] = new AdjNode(b, adj[a]);
        adj[b] = new AdjNode(a, adj[b]);
        return true;
    }

    bool removeEdge(int a, int b) {
        if (a < 0 || b < 0 || a >= n || b >= n) return false;
        bool r1 = removeDirected(adj[a], b);
        bool r2 = removeDirected(adj[b], a);
        return r1 && r2;
    }

    void display() const {
        if (n == 0) { std::cout << "  (no facilities)\n"; return; }
        for (int i = 0; i < n; ++i) {
            std::cout << std::right << std::setw(2) << i << ") " << std::left << std::setw(18) << names[i] << " -> ";
            if (!adj[i]) std::cout << "(no connections)";
            for (AdjNode* e = adj[i]; e; e = e->next) std::cout << names[e->to] << (e->next ? ", " : "");
            std::cout << "\n";
        }
    }

    // BFS: shortest route (fewest hops) between two facilities
    bool shortestPath(int s, int t) const {
        if (s < 0 || t < 0 || s >= n || t >= n) return false;
        int* parent = new int[n]; bool* vis = new bool[n]; int* q = new int[n];
        for (int i = 0; i < n; ++i) { parent[i] = -1; vis[i] = false; }
        int head = 0, tail = 0;
        q[tail++] = s; vis[s] = true;
        while (head < tail) {
            int u = q[head++];
            if (u == t) break;
            for (AdjNode* e = adj[u]; e; e = e->next)
                if (!vis[e->to]) { vis[e->to] = true; parent[e->to] = u; q[tail++] = e->to; }
        }
        bool found = vis[t];
        if (found) {
            int* path = new int[n]; int len = 0;
            for (int v = t; v != -1; v = parent[v]) path[len++] = v;
            std::cout << "Route: ";
            for (int i = len - 1; i >= 0; --i) std::cout << names[path[i]] << (i ? " -> " : "");
            std::cout << "\nHops : " << len - 1 << "\n";
            delete[] path;
        }
        delete[] parent; delete[] vis; delete[] q;
        return found;
    }

    void dfs(int s) const {
        if (s < 0 || s >= n) return;
        bool* visited = new bool[n];
        for (int i = 0; i < n; ++i) visited[i] = false;
        std::cout << "DFS from " << names[s] << ": ";
        dfsVisit(s, visited);
        std::cout << "\n";
        delete[] visited;
    }

    int vertexCount() const { return n; }
    const std::string& nameOf(int i) const { return names[i]; }
};
#endif
