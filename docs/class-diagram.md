
# Class Diagram Sistem Pencarian Jalur Evakuasi

```mermaid
classDiagram
    class Node {
        +string code
        +string name
        +string type
    }

    class Edge {
        +int to
        +int meters
        +bool blocked
    }

    class EvacGraph {
        -vector~Node~ nodes
        -vector~vector~Edge~~ adj
        -unordered_map~string, int~ index
        -rebuildIndex()
        +size() int
        +searchNode(code) int
        +addNode(node) bool
        +deleteNode(code) bool
        +addEdge(from, to, meters) bool
        +setBlocked(from, to, blocked) bool
        +distanceBetween(a, b) int
        +getNode(id) Node
        +displayGraph() void
        +bfs(startCode, goalCode) vector~int~
        +dfs(startCode, goalCode, maxPaths) vector~vector~int~~
        +pathDistance(path) int
    }

    EvacGraph "1" *-- "0..*" Node : menyimpan data lokasi
    EvacGraph "1" *-- "0..*" Edge : menyimpan hubungan jalan
```
