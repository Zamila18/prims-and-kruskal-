
#include <bits/stdc++.h>
using namespace std;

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
        return (parent[i] == i) ? i : (parent[i] = find(parent[i]));  // Path compression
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

int main() {
    int V, E;
    cout << "Enter the number of vertices: ";
    cin >> V;
    cout << "Enter the number of edges: ";
    cin >> E;

    vector<vector<int>> edges(E);
    cout << "Enter each edge in the format (node1 node2):\n";
    for (int i = 0; i < E; ++i) {
        int u, v;
        cin >> u >> v;
        edges[i] = {u, v};
    }

    DSU ds(V);
    int cntExtras = 0;

    // Process all edges
    for (auto& edge : edges) {
        int u = edge[0], v = edge[1];
        if (ds.find(u) != ds.find(v)) {
            ds.unite(u, v);
        } else {
            cntExtras++;  // Count the extra edges
        }
    }

    // Count the number of disconnected components
    int cntC = 0;
    for (int i = 0; i < V; i++) {
        if (ds.find(i) == i) cntC++;
    }

    // The minimum number of operations to make the graph connected
    int ans = cntC - 1;
    if (cntExtras >= ans) cout << "Minimum operations required: " << ans << endl;
    else cout << "Not possible to make the graph connected with the given edges.\n";

    return 0;
}
