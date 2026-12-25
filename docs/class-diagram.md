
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
    }

    EvacGraph "1" *-- "0..*" Node : menyimpan
    EvacGraph "1" *-- "0..*" Edge : mengelola
```
