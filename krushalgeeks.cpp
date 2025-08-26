#include <bits/stdc++.h>
using namespace std;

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
        int s1 = find(x);
         s2 = find(y);
        if (s1 != s2) {
            if (rank[s1] < rank[s2])
             parent[s1] = s2;
            else if (rank[s1] > rank[s2])
             parent[s2] = s1;
            else
           parent[s2] = s1;
             rank[s1]++;
        }
    }
};

bool comparator(vector<int> &a, vector<int> &b) {
    return a[2] < b[2];  // Sort by weight (a[2])
}

int kruskalsMST(int V, vector<vector<int>> &edges) {

    sort(edges.begin(), edges.end(), comparator);


    DSU dsu(V);
    int cost = 0, count = 0;

    for (auto &e : edges) {
        int x = e[0], y = e[1], w = e[2];

        // Make sure that there is no cycle
        if (dsu.find(x) != dsu.find(y)) {
            dsu.unite(x, y);
            cost += w;
            if (++count == V - 1) break;
        }
    }
    return cost;
}

int main() {
    int V, E;

    cout << "Enter the number of vertices: ";
    cin >> V;
    cout << "Enter the number of edges: ";
    cin >> E;

    vector<vector<int>> edges(E);

    // Taking each edge input in the format (node1, node2, weight)
    cout << "Enter each edge in the format (node1 node2 weight):\n";
    for (int i = 0; i < E; ++i) {
        int u, v, w;
        cin >> u >> v >> w;
        edges[i] = {u, v, w};
    }

    int mstCost = kruskalsMST(V, edges);
    cout << "Total cost of MST: " << mstCost << endl;

    return 0;
}
