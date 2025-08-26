#include <bits/stdc++.h>
using namespace std;

// Disjoint Set Union (DSU) data structure
class DSU {
    vector<int> parent, rank;

public:
    DSU(int n) {
        parent.resize(n);
        rank.resize(n, 0);
        for (int i = 0; i < n; i++) {
            parent[i] = i;
        }
    }

    int find(int i) {
        return (parent[i] == i) ? i : (parent[i] = find(parent[i]));
    }

    void unite(int x, int y) {
        int s1 = find(x), s2 = find(y);
        if (s1 != s2) {
            if (rank[s1] < rank[s2]) parent[s1] = s2;
            else if (rank[s1] > rank[s2]) parent[s2] = s1;
            else parent[s2] = s1, rank[s1]++;
        }
    }
};

// Comparator to sort edges by weight
bool comparator(vector<int>& a, vector<int>& b) {
    return a[2] < b[2];  // Sort by weight (edge[2])
}

// Kruskal's Algorithm to find the Minimum Spanning Tree (MST)
pair<int, long long> kruskalsMST(int V, vector<vector<int>>& edges, int B) {
    // Sort all edges by weight
    sort(edges.begin(), edges.end(), comparator);

    DSU dsu(V);
    int totalCost = 0;
    int edgesUsed = 0;
    long long totalMSTCount = 1;  // To store the number of MSTs

    for (int i = 0; i < edges.size(); i++) {
        int x = edges[i][0], y = edges[i][1], w = edges[i][2];

        if (dsu.find(x) != dsu.find(y)) {
            dsu.unite(x, y);
            totalCost += w;
            edgesUsed++;

            if (totalCost > B) {
                return {totalCost, 0}; // No valid MST possible within the budget
            }

            if (edgesUsed == V - 1) break;
        }
        // Counting the number of ways to choose edges with the same weight
        else if (i > 0 && edges[i][2] == edges[i-1][2]) {
            int possibleEdges = 0;
            while (i < edges.size() && edges[i][2] == edges[i-1][2]) {
                possibleEdges++;
                i++;
            }
            totalMSTCount *= possibleEdges;
        }
    }

    return {totalCost, totalMSTCount};
}

int main() {
    int V, E, B;
    cout << "Enter the number of vertices: ";
    cin >> V;
    cout << "Enter the number of edges: ";
    cin >> E;
    cout << "Enter the budget B: ";
    cin >> B;

    vector<vector<int>> edges(E);

    cout << "Enter each edge in the format (node1 node2 weight):\n";
    for (int i = 0; i < E; ++i) {
        int u, v, w;
        cin >> u >> v >> w;
        edges[i] = {u, v, w};  // Store the edge {node1, node2, weight}
    }

    // Solve Problem 1 and Problem 2 using Kruskal's Algorithm
    auto result = kruskalsMST(V, edges, B);

    // For Problem 1 (Spanning Subgraphs with Budget Limit)
    if (result.first == 0) {
        cout << "No valid subgraph can be formed within the budget." << endl;
    } else {
        cout << "Minimum cost of MST within the budget: " << result.first << endl;
    }

    // For Problem 2 (Counting the Number of Distinct MSTs)
    cout << "Number of distinct MSTs: " << result.second << endl;

    return 0;
}

