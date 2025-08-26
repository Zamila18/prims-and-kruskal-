#include <bits/stdc++.h>
using namespace std;

// Function to find the minimum cost to connect all the cities
int findMST(int n, vector<vector<int>>& edges) {
    vector<vector<pair<int, int>>> adj(n + 1); // 1-based indexing

    // Convert edge list to adjacency list (1-based indexing adjustment)
    for (auto& edge : edges) {
        int u = edge[0], v = edge[1], w = edge[2];
        adj[u].push_back({w, v});
        adj[v].push_back({w, u});
    }

    // Min-Heap (Priority Queue) to store {weight, node}
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;

    vector<bool> inMST(n + 1, false); // To keep track of included nodes
    pq.push({0, 1});  // Start from node **1** instead of 0
    int mstCost = 0;  // Store MST Cost

    while (!pq.empty()) {
        auto tmp = pq.top(); // Get the node with the smallest weight
        int w = tmp.first;
        int u = tmp.second;
        pq.pop();

        // If the node is already in MST, ignore it
        if (inMST[u]) continue;
        inMST[u] = true;
        mstCost += w; // Add weight to MST cost

        // Process all adjacent nodes
        for (auto& it : adj[u]) {
            int weight = it.first;
            int v = it.second;

            if (!inMST[v]) {
                pq.push({weight, v});
            }
        }
    }

    return mstCost;
}

// Driver function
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

    // Calculate and print the MST cost
    cout << "Minimum cost to connect all cities: " << findMST(V, edges) << endl;

    return 0;
}

