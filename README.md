# C++ Algorithm Templates

A collection of **commonly used C++ algorithm and data structure templates** for competitive programming and quick prototyping. This repository includes ready-to-use code for segment trees, Fenwick trees, graph algorithms, DP templates, and more.  

## Features

- **Segment Tree:** Range minimum query, point update, range update with lazy propagation.  
- **Fenwick Tree / Binary Indexed Tree:** Point updates, range updates, prefix/range sum queries.  
- **Graph Algorithms:** BFS, DFS, Dijkstra, Bellman-Ford, Kruskal, Prim.  
- **Dynamic Programming Templates:** 1D/2D DP structures, memoization examples.  
- **Miscellaneous Utilities:** GCD, LCM, modular arithmetic, prime checking, factorials.  

## File Structure


```
/Template
│
├── Data Structure/
│ ├── segment_tree.cpp
│ ├── segment_tree_with_opps.cpp
│ ├── segment_tree_with_range_update.cpp
│ ├── fenwick_tree_with_opps.cpp
| ├── fenwick_tree_with_range_update.cpp
│ └── fenwick_tree.cpp
│
├── Graph/
│ ├── bfs.cpp
│ ├── dfs.cpp
│ ├── dijkstra.cpp
│ └── kruskal.cpp
│
├── Tree/
| ├── bfs.cpp
│ ├── dfs.cpp
│ └── 
├── DP/
│ ├── knapsack.cpp
│ └── lcs.cpp
│
├── Math/
│ ├── gcd_lcm.cpp
│ └── modular_arithmetic.cpp
│
└── README.md
```


## Getting Started

1. Clone the repository:

```bash
git clone https://github.com/yourusername/cpp-algo-templates.git
cd cpp-algo-templates
```
Open the required template file in your favorite IDE or text editor.

Include or copy the class/function you need into your solution file.

Compile using g++ with C++17 (or later):
```bash
g++ -std=c++17 your_file.cpp -o output
./output
```
## Contributing

Contributions are welcome! You can:

Add new algorithm templates.

Optimize existing code.

Improve documentation and examples.

Please create a pull request or open an issue before making major changes.

## License

This repository is licensed under the MIT License. See LICENSE for details.