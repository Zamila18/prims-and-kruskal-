#include <bits/stdc++.h>
using namespace std;

// Disjoint set data struture
class DSU {
    vector<int> parent, rank;

public:
    DSU(int n) {
        parent.resize(n);
        rank.resize(n);
        for (int i = 0; i < n; i++) {
            parent[i] = i;
            rank[i] = 1;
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

bool comparator(vector<int> &a, vector<int> &b) {
    return a[2] < b[2];  // Sort by weight (a[2])
}

int secondMST(int V, vector<vector<int>> &edges) {
    // Sort all edges
    sort(edges.begin(), edges.end(), comparator);

    // Traverse edges in sorted order
    DSU dsu(V);
    int cost = 0, count = 0;

    // to store the edges of mst
    vector<int> mstEdges;

    for (int i = 0; i < edges.size(); i++) {
        int x = edges[i][0], y = edges[i][1], w = edges[i][2];

        // Make sure that there is no cycle
        if (dsu.find(x) != dsu.find(y)) {
            dsu.unite(x, y);
            cost += w;

            // add the edge in mst
            mstEdges.push_back(i);
            if (++count == V - 1) break;
        }
    }

    int res = INT_MAX;

    // remove each edge of the mst and check
    // if it is possible to form a new mst
    for (int i = 0; i < mstEdges.size(); i++) {

        // create a new dsu for each edge
        DSU dsu2 = DSU(V);
        int newCost = 0, newCount = 0;

        for (int j = 0; j < edges.size(); j++) {

            // skip the edge which is removed
            if (j == mstEdges[i]) continue;
            int x = edges[j][0], y = edges[j][1], w = edges[j][2];

            // Make sure that there is no cycle
            if (dsu2.find(x) != dsu2.find(y)) {
                dsu2.unite(x, y);
                newCost += w;

                if (++newCount == V - 1) break;
            }
        }

        // check if it is possible to form a new mst
        if (newCount == V - 1) res = min(res, newCost);
    }

    return res;
}

int main() {
    int V, E;

    cout << "Enter the number of cities (vertices): ";
    cin >> V;
    cout << "Enter the number of roads (edges): ";
    cin >> E;

    vector<vector<int>> edges(E);

    // Input: List of edges {u, v, weight} (1-based indexing)
    cout << "Enter each edge in the format (u v weight):\n";
    for (int i = 0; i < E; ++i) {
        int u, v, w;
        cin >> u >> v >> w;
        edges[i] = {u, v, w};  // Store the edge {node1, node2, weight}
    }

    // Calculate and print the second minimum spanning tree cost
    cout << "Second Minimum Spanning Tree cost: " << secondMST(V, edges) << endl;

    return 0;
}

