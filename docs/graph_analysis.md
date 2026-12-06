# Graph Theory Laboratory

## Objective
This lab introduces a simple graph representation and explores core graph operations and algorithms.

## Required operations
Students must implement:

- addVertex
- addEdge
- removeVertex
- removeEdge
- containsVertex
- containsEdge
- neighbors
- weight
- BFS
- DFS
- hasPath
- shortestPath

## Analysis expectations
Students should explain:

- the adjacency list representation and its benefits;
- the time complexity of graph traversal operations;
- the difference between BFS and DFS;
- why shortest path is more complex than connectivity testing;
- how edge weights affect shortest path calculations;
- how graph algorithms scale for large networks.

## Big-O focus
Students should discuss:

- vertex insertion and lookup cost;
- adjacency list traversal cost;
- BFS and DFS complexity;
- path detection and shortest-path complexity;
- space complexity for a sparse graph representation.

## Short writing prompt

For this lab I built a directed graph in C++ using an adjacency list, which is an unordered_map from each vertex to a vector of its neighbors. The edge weights are stored in a separate map. I implemented all the required operations, including BFS, DFS, hasPath, and shortestPath.
BFS vs. DFS: BFS uses a queue and visits vertices level by level. DFS uses a stack and goes as deep as it can before backing up. Both visit each reachable vertex once.
hasPath vs. shortestPath: hasPath only needs a yes or no, so it can stop as soon as it finds the target. shortestPath also has to track how it reached each vertex and rebuild the path, so it takes more work and memory.
Weights: My shortestPath uses BFS, so it finds the fewest edges and ignores weights. With weights, you would need something like Dijkstra's algorithm.
Big-O: addVertex and containsVertex are `O(1)` on average. addEdge, containsEdge, and removeEdge are `O(m)`, where m is the number of neighbors. removeVertex is `O(V + E)`. BFS, DFS, hasPath, and shortestPath are about `O(V + E)`, a little more in my code because neighbors() sorts. Space is `O(V + E)`.
Adjacency lists are better for sparse graphs because a matrix always uses `V × V` space, even when most of it is empty. A list only stores real edges. A weighted graph is more realistic for a map app, where cities are vertices and roads are edges. Roads have different distances or travel times, so an unweighted graph would treat a 5 minute road and a 3 hour road the same.
