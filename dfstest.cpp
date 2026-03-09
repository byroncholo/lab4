
/*

Name : Byron Cholo
Date: 03/08/2026

This program implement the depth-first search algprithm (iterative) and prints the 
node´s values as the traversing progress.

*/

#include <iostream>

using namespace std;
const int MAX = 100;

class Stack{
  private:
    int data[MAX];
    int top;

  public:
    Stack(){
      top = -1;
    }

    bool IsEmpty(){
      return top == -1;
    }

    void push(int x){
      if (top < MAX - 1){
        top++;
        data[top] = x;
      }
      else{
        cout << "Stack overflow" << endl;
      }
    }


    int pop(){
      if (!IsEmpty()){
        int x = data[top];
        top--;
        return x;
      }
      else{
        cout << "Stack underflow" << endl;
        return -1;
      }
    }
};

// Create a class for graph
class Graph {
  private:
  int Vertex;
  int adj[MAX][MAX];

  public:
    Graph(int v){
      Vertex = v;
      for(int i=1; i <= Vertex; i++){
        for (int j =1; j <= Vertex; j++){
          adj[i][j] = 0;
        }
      }
    }

  void addEdge(int u, int v){
    adj[u][v] = 1;
    adj[v][u] = 1; // if the graph is undirected
  }
  void DepthFirstSearch(int i);
  //friend int main();
};



// Depth-first traversal using adjecency matrix
void Graph :: DepthFirstSearch(int i)
{
  int k, j;
  int visited[MAX];
  
  // intialize all the vertices as unvisited
  for (k = 0; k < Vertex; k++)
  visited[k] = 0;  
  
  Stack S;
  S.push(i);

  while(!S.IsEmpty())
  {
    j = S.pop();

    if (!visited[j]){
      visited[j] = 1;
      cout << j << " ";

      // push in ascending order
      for (k = Vertex; k >= 1; k--)
      {
        if (adj[j][k] && !visited[k])
          S.push(k);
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

  cout << "DFS traversal: " << endl;
  g.DepthFirstSearch(1);
  cout << endl;
}
