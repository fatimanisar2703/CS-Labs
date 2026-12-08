#include <iostream>
#include <vector>
#include <algorithm>
#include <set>
#include <tuple>
#include <climits>
using namespace std;

struct Edge {
    int u, v, weight;
};

// Store MST edges for comparison
typedef set<tuple<int, int, int>> EdgeSet;

// Prim's Algorithm
int prim(vector<vector<Edge>>& graph, int n,
         int start, EdgeSet& mst) {

    vector<bool> visited(n, false);
    visited[start] = true;

    int cost = 0;

    cout << "\nPrim's MST:\n";

    for (int i = 0; i < n - 1; i++) {

        Edge smallest;
        int minWeight = INT_MAX;
        bool found = false;

        // Find minimum edge from visited vertices
        for (int u = 0; u < n; u++) {

            if (visited[u]) {

                for (Edge e : graph[u]) {

                    if (!visited[e.v] &&
                        (!found || e.weight < minWeight)) {

                        minWeight = e.weight;
                        smallest = e;
                        found = true;
                    }
                }
            }
        }

        visited[smallest.v] = true;
        cost += smallest.weight;

        cout << smallest.u << " - " << smallest.v
             << " : " << smallest.weight << endl;

        // Store edge in normalized order
        mst.insert(make_tuple(
            min(smallest.u, smallest.v),
            max(smallest.u, smallest.v),
            smallest.weight));
    }

    cout << "Total Cost: " << cost << endl;

    return cost;
}

// Find parent of a vertex
int findParent(vector<int>& parent, int x) {

    if (parent[x] != x)
        parent[x] = findParent(parent, parent[x]);

    return parent[x];
}

// Compare edges according to weight
bool compare(Edge a, Edge b) {
    return a.weight < b.weight;
}

// Kruskal's Algorithm
int kruskal(vector<Edge> edges, int n, EdgeSet& mst) {

    sort(edges.begin(), edges.end(), compare);

    vector<int> parent(n);

    for (int i = 0; i < n; i++)
        parent[i] = i;

    int cost = 0;
    int count = 0;

    cout << "\nKruskal's MST:\n";

    for (Edge e : edges) {

        int p1 = findParent(parent, e.u);
        int p2 = findParent(parent, e.v);

        // Select edge if it does not form a cycle
        if (p1 != p2) {

            parent[p1] = p2;

            cost += e.weight;
            count++;

            cout << e.u << " - " << e.v
                 << " : " << e.weight << endl;

            mst.insert(make_tuple(
                min(e.u, e.v),
                max(e.u, e.v),
                e.weight));

            if (count == n - 1)
                break;
        }
    }

    cout << "Total Cost: " << cost << endl;

    return cost;
}

int main() {

    int n, e, start;

    cout << "Enter number of vertices: ";
    cin >> n;

    cout << "Enter number of edges: ";
    cin >> e;

    vector<vector<Edge>> graph(n);
    vector<Edge> edges;

    cout << "Enter source, destination and weight:\n";

    for (int i = 0; i < e; i++) {

        int u, v, w;
        cin >> u >> v >> w;

        // Undirected adjacency list
        graph[u].push_back({u, v, w});
        graph[v].push_back({v, u, w});

        edges.push_back({u, v, w});
    }

    cout << "Enter starting vertex for Prim: ";
    cin >> start;

    EdgeSet primMST, kruskalMST;

    int primCost = prim(graph, n, start, primMST);
    int kruskalCost = kruskal(edges, n, kruskalMST);

    cout << "\nComparison:\n";

    if (primCost == kruskalCost)
        cout << "MST costs are the same.\n";
    else
        cout << "MST costs are different.\n";

    if (primMST == kruskalMST)
        cout << "Edge sets are identical.\n";
    else
        cout << "Edge sets are different.\n";

    return 0;
}