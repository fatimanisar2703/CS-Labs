#include <iostream>
#include <vector>
#include <queue>
using namespace std;

class Graph
{
    int V;
    vector<int>* adj;

public:

    Graph(int v)
    {
        V = v;
        adj = new vector<int>[V];
    }

    // Add edge (undirected graph)
    void addEdge(int u, int v)
    {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    // Display adjacency list
    void display()
    {
        cout << "\nAdjacency List:\n";

        for (int i = 0; i < V; i++)
        {
            cout << i << " -> ";

            for (int j = 0; j < adj[i].size(); j++)
            {
                cout << adj[i][j] << " ";
            }

            cout << endl;
        }
    }

    // Breadth First Search
    void BFS(int start)
    {
        bool* visited = new bool[V];

        for (int i = 0; i < V; i++)
            visited[i] = false;

        queue<int> q;

        visited[start] = true;
        q.push(start);

        cout << "\nBFS Traversal: ";

        while (!q.empty())
        {
            int current = q.front();
            q.pop();

            cout << current << " ";

            for (int i = 0; i < adj[current].size(); i++)
            {
                int neighbour = adj[current][i];

                if (!visited[neighbour])
                {
                    visited[neighbour] = true;
                    q.push(neighbour);
                }
            }
        }

        delete[] visited;
    }

    // Depth First Search
    void DFS(int current, bool visited[])
    {
        visited[current] = true;

        cout << current << " ";

        for (int i = 0; i < adj[current].size(); i++)
        {
            int neighbour = adj[current][i];

            if (!visited[neighbour])
            {
                DFS(neighbour, visited);
            }
        }
    }

    void startDFS(int start)
    {
        bool* visited = new bool[V];

        for (int i = 0; i < V; i++)
            visited[i] = false;

        cout << "\nDFS Traversal: ";

        DFS(start, visited);

        delete[] visited;
    }

    // Cycle detection
    bool detectCycle(int start)
    {
        bool* visited = new bool[V];

        for (int i = 0; i < V; i++)
            visited[i] = false;

        // not completed yet

        delete[] visited;

        return false;
    }
};

int main()
{
    int V, E;

    cout << "Enter number of vertices: ";
    cin >> V;

    cout << "Enter number of edges: ";
    cin >> E;

    Graph g(V);

    int u, v;

    cout << "\nEnter edges:\n";

    for (int i = 0; i < E; i++)
    {
        cin >> u >> v;
        g.addEdge(u, v);
    }

    g.display();

    int start;

    cout << "\nEnter starting vertex: ";
    cin >> start;

    if (start < 0 || start >= V)
    {
        cout << "Invalid starting vertex!";
        return 0;
    }

    g.BFS(start);

    g.startDFS(start);

    cout << "\n\nChecking cycle...";

    if (g.detectCycle(start))
        cout << "\nCycle Detected in Graph";
    else
        cout << "\nNo Cycle Found in Graph";

    return 0;
}
