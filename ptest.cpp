#include <iostream>
using namespace std;

const int MAX = 100;

class Stack {
    int data[MAX], top;
public:
    Stack() { top = -1; }
    bool IsEmpty() { return top == -1; }
    void push(int x) { if (top < MAX - 1) data[++top] = x; }
    int pop() { return IsEmpty() ? -1 : data[top--]; }
};

class Graph {
    int Vertex;
    int adj[MAX][MAX];
public:
    Graph(int v) {
        Vertex = v;
        for (int i = 0; i <= Vertex; i++)
            for (int j = 0; j <= Vertex; j++) adj[i][j] = 0;
    }
    void addEdge(int u, int v) { adj[u][v] = 1; adj[v][u] = 1; }
    
    void DepthFirstSearch(int start) {
        bool visited[MAX] = {false};
        Stack S;
        S.push(start);
        while (!S.IsEmpty()) {
            int current = S.pop();
            if (!visited[current]) {
                visited[current] = true;
                cout << current << " ";
                for (int k = Vertex; k >= 1; k--) {
                    if (adj[current][k] && !visited[k]) S.push(k);
                }
            }
        }
    }
};

int main() {
    Graph g(9);
    g.addEdge(1, 2); g.addEdge(1, 5); g.addEdge(1, 4);
    g.addEdge(2, 3); g.addEdge(2, 5); g.addEdge(3, 6);
    g.addEdge(4, 7); g.addEdge(5, 7); g.addEdge(7, 8);
    g.addEdge(8, 9);
    g.DepthFirstSearch(1);
    return 0;
}