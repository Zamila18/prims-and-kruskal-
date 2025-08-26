#include<bits/stdc++.h>
using namespace std;

int primsAlgorithm(vector<vector<pair<int, int>>>& adj, int V) {
    // Priority queue to store {weight, {node, parent}}
    priority_queue<pair<int, pair<int, int>>, vector<pair<int, pair<int, int>>>, greater<pair<int, pair<int, int>>>> pq;
    vector<bool> IsMST(V, false); // To track if the node is included in MST
    vector<int> parent(V, -1); // To store the parent of each node

    int cost = 0;
    pq.push({0, {0, -1}}); // Start from node 0 with 0 weight

    while (!pq.empty()) {
        int wt = pq.top().first;
        int node = pq.top().second.first;
        int par = pq.top().second.second;
        pq.pop();

        // If node is already included in MST, skip it
        if (IsMST[node]) continue;

        // Include the node in MST
        IsMST[node] = true;
        cost += wt;
        parent[node] = par;

        // Traverse the adjacent nodes
        for (int j = 0; j < adj[node].size(); ++j) {
            int adjNode = adj[node][j].first;
            int weight = adj[node][j].second;

            // If the adjacent node is not included in MST, push it to the priority queue
            if (!IsMST[adjNode]) {
                pq.push({weight, {adjNode, node}});
            }
        }
    }

    // Output the parent nodes (the path)
    for (int i = 0; i < V; i++) {
        cout << "Node: " << i << " Parent: " << parent[i] << endl;
    }

    // Print the path of MST from node 0 to each node
    for (int i = 0; i < V; i++) {
        cout << "Path to " << i << ": ";
        stack<int> path;
        int currentNode = i;
        while (currentNode != -1) {
            path.push(currentNode);
            currentNode = parent[currentNode];
        }
        while (!path.empty()) {
            cout << path.top() << " ";
            path.pop();
        }
        cout << endl;
    }

    return cost;
}

int main() {
    int V, E; // Number of vertices and edges
    cout << "Enter the number of vertices: ";
    cin >> V;

    vector<vector<pair<int, int>>> adj(V);

    cout << "Enter the number of edges: ";
    cin >> E;

    cout << "Enter each edge in the format (node1 node2 weight):" << endl;
    for (int i = 0; i < E; ++i) {
        int u, v, w;
        cin >> u >> v >> w;
        adj[u].push_back({v, w});
        adj[v].push_back({u, w}); // Since the graph is undirected
    }

    int cost = primsAlgorithm(adj, V);

    cout << "Total cost of MST: " << cost << endl;

    return 0;
}

/*Enter the number of vertices: 8
Enter the number of edges: 12
Enter each edge in the format (node1 node2 weight):
0 1 4
0 2 9
0 3 7
1 3 11
1 4 8
2 3 2
2 4 6
3 5 14
4 5 10
4 6 7
5 6 5
6 7 8 */
