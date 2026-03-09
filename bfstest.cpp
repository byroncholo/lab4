

// Breadth First traversal using adjecency list
// Create a class for graph

# include <iostream>

using namespace std;

const int MAX = 100;

class Queue{
private:
  int data[MAX];
  int front;
  int rear;

  public:
    Queue(){
      front = 0;
      rear = -1;
    }

    bool IsEmpty(){
      return front > rear;
    }

    void enqueue(int x){
      if (rear < MAX -1){
        rear++;
        data[rear] = x;
      } else {
        cout << "Queue overflow" << endl;
      }
    }

    int dequeue(){
      if (!IsEmpty()){
        int x = data[front];
        front++;
        return x;
      }
      else{
        cout << "Queue undeflow" << endl;
        return -1;
      }
    }
};

class Graph {
private: 
  int n;
  int adj[MAX][MAX];

public:
  Graph(int vertices){
    n = vertices;
    for (int i= 1; i <= n; i++){
      for (int j = 1; j <= n; j++){
        adj[i][j] = 0;
      }
    }
  }

  void addEdge(int u, int v){
    adj[u][v] = 1;
    adj[v][u] = 1; // if the graph is undirected
  }

  void BreadthFirstSearch(int i);
      
};



void Graph :: BreadthFirstSearch(int i)
{
  int k, j;
  int visited[MAX];
  Queue Q;
  // mark all the vertices as unvisited
  for (k = 1; k <= n; k++)
    visited[k] = 0;
  visited[i] = 1;
  Q.enqueue(i);
  while (!Q.IsEmpty())
  {
    j = Q.dequeue();
    cout << j << " ";
    for (k=1; k <= n; k++)
    {
      if (adj[j][k] && !visited[k])
      {
        visited[k] = 1;
        Q.enqueue(k);
      } 
    }
  }
}

int main(){
  Graph g(9);

  g.addEdge(1,2);
  g.addEdge(1,5);
  g.addEdge(1,4);
  g.addEdge(2,3);
  g.addEdge(2,5);
  g.addEdge(3,6);
  g.addEdge(4,7);
  g.addEdge(5,7);
  g.addEdge(7,8);
  g.addEdge(8,9);

  cout << "BFS traversal: " << endl;
  g.BreadthFirstSearch(1);
  cout << endl;

  return 0;

}



