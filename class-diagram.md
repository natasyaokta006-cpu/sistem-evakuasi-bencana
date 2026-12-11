# Class Diagram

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
      -unordered_map~string,int~ index
      -void rebuildIndex()
      +int size() const
      +int searchNode(string code) const
      +Node getNode(int id) const
      +bool addNode(Node node)
      +bool deleteNode(string code)
      +bool addEdge(string from, string to, int meters)
      +bool setBlocked(string from, string to, bool blocked)
      +int distanceBetween(int a, int b) const
      +int pathDistance(vector~int~ path) const
      +void displayGraph() const
      +vector~int~ bfs(string startCode, string goalCode) const
      +vector~vector~int~~ dfs(string startCode, string goalCode, int maxPaths) const
    }

    EvacGraph "1" o-- "*" Node
    EvacGraph "1" o-- "*" Edge
```

**Catatan:** `Node` menyimpan identitas lokasi. `Edge` menyimpan tujuan indeks tetangga, jarak simulasi, dan status jalan. `EvacGraph` mengelola graph beserta operasi dan algoritma pencarian.
