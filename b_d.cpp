// #include <iostream>
// #include <vector>
// #include <queue>
// #include <stack>
// #include <omp.h>

// using namespace std;

// vector<vector<int>> graph;
// vector<int> visited;

// // Sequential BFS
// void sequentialBFS(int start, int vertices)
// {
//     visited.assign(vertices, 0);

//     queue<int> q;
//     q.push(start);
//     visited[start] = 1;

//     cout << "\nSequential BFS: ";

//     while (!q.empty())
//     {
//         int node = q.front();
//         q.pop();

//         cout << node << " ";

//         for (int neighbor : graph[node])
//         {
//             if (!visited[neighbor])
//             {
//                 visited[neighbor] = 1;
//                 q.push(neighbor);
//             }
//         }
//     }
// }

// // Parallel BFS
// void parallelBFS(int start, int vertices)
// {
//     visited.assign(vertices, 0);

//     queue<int> q;
//     q.push(start);
//     visited[start] = 1;

//     cout << "\nParallel BFS: ";

//     while (!q.empty())
//     {
//         int node = q.front();
//         q.pop();

//         cout << node << " ";

//         #pragma omp parallel for
//         for (int i = 0; i < graph[node].size(); i++)
//         {
//             int neighbor = graph[node][i];

//             if (!visited[neighbor])
//             {
//                 #pragma omp critical
//                 {
//                     if (!visited[neighbor])
//                     {
//                         visited[neighbor] = 1;
//                         q.push(neighbor);
//                     }
//                 }
//             }
//         }
//     }
// }

// // Sequential DFS
// void sequentialDFS(int start, int vertices)
// {
//     visited.assign(vertices, 0);

//     stack<int> st;
//     st.push(start);

//     cout << "\nSequential DFS: ";

//     while (!st.empty())
//     {
//         int node = st.top();
//         st.pop();

//         if (!visited[node])
//         {
//             visited[node] = 1;
//             cout << node << " ";

//             for (int neighbor : graph[node])
//             {
//                 if (!visited[neighbor])
//                 {
//                     st.push(neighbor);
//                 }
//             }
//         }
//     }
// }

// // Parallel DFS
// void parallelDFS(int start, int vertices)
// {
//     visited.assign(vertices, 0);

//     stack<int> st;
//     st.push(start);

//     cout << "\nParallel DFS: ";

//     while (!st.empty())
//     {
//         int node = st.top();
//         st.pop();

//         if (!visited[node])
//         {
//             visited[node] = 1;
//             cout << node << " ";

//             #pragma omp parallel for
//             for (int i = 0; i < graph[node].size(); i++)
//             {
//                 int neighbor = graph[node][i];

//                 if (!visited[neighbor])
//                 {
//                     #pragma omp critical
//                     {
//                         if (!visited[neighbor])
//                         {
//                             st.push(neighbor);
//                         }
//                     }
//                 }
//             }
//         }
//     }
// }

// int main()
// {
//     int vertices, edges;

//     cout << "Enter number of vertices: ";
//     cin >> vertices;

//     graph.resize(vertices);

//     cout << "Enter number of edges: ";
//     cin >> edges;

//     cout << "Enter edges (u v):\n";

//     for (int i = 0; i < edges; i++)
//     {
//         int u, v;
//         cin >> u >> v;

//         graph[u].push_back(v);
//         graph[v].push_back(u); // Undirected graph
//     }

//     int start;
//     cout << "Enter starting vertex: ";
//     cin >> start;

//     // Sequential BFS Time
//     double start_time = omp_get_wtime();
//     sequentialBFS(start, vertices);
//     double end_time = omp_get_wtime();

//     cout << "\nSequential BFS Time: "
//          << end_time - start_time << " seconds\n";

//     // Parallel BFS Time
//     start_time = omp_get_wtime();
//     parallelBFS(start, vertices);
//     end_time = omp_get_wtime();

//     cout << "\nParallel BFS Time: "
//          << end_time - start_time << " seconds\n";

//     // Sequential DFS Time
//     start_time = omp_get_wtime();
//     sequentialDFS(start, vertices);
//     end_time = omp_get_wtime();

//     cout << "\nSequential DFS Time: "
//          << end_time - start_time << " seconds\n";

//     // Parallel DFS Time
//     start_time = omp_get_wtime();
//     parallelDFS(start, vertices);
//     end_time = omp_get_wtime();

//     cout << "\nParallel DFS Time: "
//          << end_time - start_time << " seconds\n";

//     return 0;
// }










// g++ -fopenmp bfs_dfs.cpp -o bfs_dfs



// ./bfs_dfs



// Enter number of vertices: 5
// Enter number of edges: 4
// Enter edges (u v):
// 0 1
// 0 2
// 1 3
// 2 4
// Enter starting vertex: 0