#include <algorithm>
#include <cctype>
#include <iostream>
#include <queue>
#include <stack>
#include <string>
#include <unordered_map>
#include <vector>

using namespace std;

string toKey(string s) {
    transform(s.begin(), s.end(), s.begin(),
              [](unsigned char c) { return static_cast<char>(toupper(c)); });
    return s;
}

string readText(const string& prompt) {
    string value;
    cout << prompt;
    getline(cin, value);
    return value;
}

int readInt(const string& prompt) {
    while (true) {
        string input = readText(prompt);
        try {
            size_t pos = 0;
            int value = stoi(input, &pos);
            if (pos == input.size()) return value;
        } catch (...) {}
        cout << "Input harus berupa angka. Coba lagi.\n";
    }
}

struct Node {
    string code;
    string name;
    string type;
};

struct Edge {
    int to;
    int meters;
    bool blocked = false;
};

class EvacGraph {
private:
    vector<Node> nodes;
    vector<vector<Edge>> adj;
    unordered_map<string, int> index;

    void rebuildIndex() {
        index.clear();
        for (int i = 0; i < static_cast<int>(nodes.size()); i++)
            index[toKey(nodes[i].code)] = i;
    }

public:
    int size() const { return static_cast<int>(nodes.size()); }

    int searchNode(const string& code) const {
        auto it = index.find(toKey(code));
        if (it == index.end()) return -1;
        return it->second;
    }

    bool addNode(const Node& node) {
        if (node.code.empty() || node.name.empty() || node.type.empty()) return false;
        if (searchNode(node.code) != -1) return false;
        nodes.push_back(node);
        adj.push_back({});
        rebuildIndex();
        return true;
    }

    bool deleteNode(const string& code) {
        int id = searchNode(code);
        if (id == -1) return false;

        nodes.erase(nodes.begin() + id);
        adj.erase(adj.begin() + id);

        for (auto& edges : adj) {
            edges.erase(remove_if(edges.begin(), edges.end(),
                                  [id](const Edge& e) { return e.to == id; }), edges.end());
            for (Edge& e : edges) {
                if (e.to > id) e.to--;
            }
        }
        rebuildIndex();
        return true;
    }

    bool addEdge(const string& from, const string& to, int meters) {
        int a = searchNode(from);
        int b = searchNode(to);
        if (a == -1 || b == -1 || a == b || meters <= 0) return false;
        for (const Edge& e : adj[a]) if (e.to == b) return false;
        adj[a].push_back({b, meters, false});
        adj[b].push_back({a, meters, false});
        return true;
    }

    bool setBlocked(const string& from, const string& to, bool blocked) {
        int a = searchNode(from), b = searchNode(to);
        if (a == -1 || b == -1) return false;
        bool found = false;
        for (Edge& e : adj[a]) if (e.to == b) { e.blocked = blocked; found = true; }
        for (Edge& e : adj[b]) if (e.to == a) e.blocked = blocked;
        return found;
    }

    int distanceBetween(int a, int b) const {
        for (const Edge& e : adj[a]) if (e.to == b) return e.meters;
        return -1;
    }

    const Node& getNode(int id) const { return nodes[id]; }

    void displayGraph() const {
        cout << "\n=== DATA LOKASI ===\n";
        cout << "Kode\tNama Lokasi\t\t\tJenis\n";
        cout << "------------------------------------------------------------\n";
        for (const Node& n : nodes)
            cout << n.code << "\t" << n.name << "\t\t" << n.type << "\n";

        cout << "\n=== HUBUNGAN JALAN ===\n";
        for (int i = 0; i < size(); i++) {
            for (const Edge& e : adj[i]) {
                if (e.to > i) {
                    cout << nodes[i].code << " -- " << nodes[e.to].code
                         << " : " << e.meters << " meter";
                    if (e.blocked) cout << " [TERBLOKIR]";
                    cout << "\n";
                }
            }
        }
    }

    // BFS menggunakan Queue untuk mencari jalur dengan jumlah sisi paling sedikit.
    vector<int> bfs(const string& startCode, const string& goalCode) const {
        int start = searchNode(startCode), goal = searchNode(goalCode);
        if (start == -1 || goal == -1) return {};

        vector<bool> visited(size(), false);
        vector<int> parent(size(), -1);
        queue<int> q;

        visited[start] = true;
        q.push(start);

        while (!q.empty()) {
            int current = q.front();
            q.pop();
            if (current == goal) break;

            for (const Edge& e : adj[current]) {
                if (!e.blocked && !visited[e.to]) {
                    visited[e.to] = true;
                    parent[e.to] = current;
                    q.push(e.to);
                }
            }
        }

        if (!visited[goal]) return {};
        vector<int> path;
        for (int at = goal; at != -1; at = parent[at]) path.push_back(at);
        reverse(path.begin(), path.end());
        return path;
    }

    // DFS iteratif menggunakan Stack; menghasilkan maksimal 8 jalur sederhana.
    vector<vector<int>> dfs(const string& startCode, const string& goalCode,
                            int maxPaths = 8) const {
        int start = searchNode(startCode), goal = searchNode(goalCode);
        vector<vector<int>> results;
        if (start == -1 || goal == -1) return results;

        stack<vector<int>> st;
        st.push({start});
        while (!st.empty() && static_cast<int>(results.size()) < maxPaths) {
            vector<int> path = st.top();
            st.pop();
            int current = path.back();

            if (current == goal) {
                results.push_back(path);
                continue;
            }

            // Dibalik agar urutan pemeriksaan mengikuti urutan data adjacency list.
            for (int i = static_cast<int>(adj[current].size()) - 1; i >= 0; i--) {
                const Edge& e = adj[current][i];
                if (e.blocked) continue;
                if (find(path.begin(), path.end(), e.to) != path.end()) continue;
                vector<int> nextPath = path;
                nextPath.push_back(e.to);
                st.push(nextPath);
            }
        }
        return results;
    }

    int pathDistance(const vector<int>& path) const {
        int total = 0;
        for (size_t i = 0; i + 1 < path.size(); i++) {
            int d = distanceBetween(path[i], path[i + 1]);
            if (d < 0) return -1;
            total += d;
        }
        return total;
    }
};

EvacGraph buildResidentialGraph() {
    EvacGraph g;
    g.addNode({"A", "Permukiman Warga", "Permukiman"});
    g.addNode({"B", "Persimpangan Utara", "Persimpangan"});
    g.addNode({"C", "Balai Desa", "Fasilitas Umum"});
    g.addNode({"D", "Sekolah", "Fasilitas Umum"});
    g.addNode({"E", "Puskesmas", "Fasilitas Umum"});
    g.addNode({"F", "Tempat Pengungsian", "Pengungsian"});

    g.addEdge("A", "B", 100);
    g.addEdge("A", "C", 150);
    g.addEdge("B", "D", 120);
    g.addEdge("C", "D", 100);
    g.addEdge("C", "E", 200);
    g.addEdge("D", "F", 180);
    g.addEdge("E", "F", 120);
    return g;
}

void printPath(const EvacGraph& g, const vector<int>& path) {
    if (path.empty()) {
        cout << "Jalur tidak ditemukan.\n";
        return;
    }
    for (size_t i = 0; i < path.size(); i++) {
        cout << g.getNode(path[i]).code << " - " << g.getNode(path[i]).name;
        if (i + 1 < path.size()) cout << "\n  |\n  v\n";
    }
    cout << "\nTotal jarak: " << g.pathDistance(path) << " meter\n";
}

void addLocation(EvacGraph& g) {
    Node n;
    n.code = readText("Masukkan kode lokasi: ");
    n.name = readText("Masukkan nama lokasi: ");
    n.type = readText("Masukkan jenis lokasi: ");
    if (g.addNode(n)) cout << "Data lokasi berhasil ditambahkan.\n";
    else cout << "Gagal menambahkan. Kode mungkin sudah digunakan atau data kosong.\n";
}

void deleteLocation(EvacGraph& g) {
    string code = readText("Masukkan kode lokasi yang akan dihapus: ");
    if (g.deleteNode(code)) cout << "Lokasi dan semua hubungan jalannya berhasil dihapus.\n";
    else cout << "Lokasi tidak ditemukan.\n";
}

void searchLocation(const EvacGraph& g) {
    string code = readText("Masukkan kode lokasi yang dicari: ");
    int id = g.searchNode(code);
    if (id == -1) cout << "Lokasi tidak ditemukan.\n";
    else {
        const Node& n = g.getNode(id);
        cout << "Lokasi ditemukan\nKode : " << n.code
             << "\nNama : " << n.name << "\nJenis: " << n.type << "\n";
    }
}

void addRoad(EvacGraph& g) {
    string a = readText("Kode lokasi pertama: ");
    string b = readText("Kode lokasi kedua: ");
    int meters = readInt("Jarak jalan (meter): ");
    if (g.addEdge(a, b, meters)) cout << "Jalur berhasil ditambahkan.\n";
    else cout << "Gagal menambahkan jalur. Periksa kode, jarak, atau jalur duplikat.\n";
}

void blockRoad(EvacGraph& g) {
    string a = readText("Kode lokasi pertama: ");
    string b = readText("Kode lokasi kedua: ");
    string answer = toKey(readText("Blokir jalur? (Y/T): "));
    if (answer != "Y" && answer != "T") {
        cout << "Pilihan tidak valid.\n";
        return;
    }
    if (g.setBlocked(a, b, answer == "Y")) cout << "Status jalur berhasil diperbarui.\n";
    else cout << "Jalur tidak ditemukan.\n";
}

int main() {
    EvacGraph graph = buildResidentialGraph();
    cout << "===============================================\n";
    cout << " SISTEM PENCARIAN JALUR EVAKUASI BENCANA\n";
    cout << " Graph Permukiman Warga | BFS dan DFS\n";
    cout << "===============================================\n";

    while (true) {
        cout << "\nMENU UTAMA\n";
        cout << "1. Tampilkan data lokasi dan jalur\n";
        cout << "2. Cari jalur evakuasi (BFS)\n";
        cout << "3. Cari jalur alternatif (DFS)\n";
        cout << "4. Tambah lokasi\n";
        cout << "5. Hapus lokasi\n";
        cout << "6. Cari lokasi\n";
        cout << "7. Tambah hubungan jalan\n";
        cout << "8. Blokir / buka jalan (simulasi banjir)\n";
        cout << "0. Keluar\n";
        int choice = readInt("Pilih menu: ");

        if (choice == 0) {
            cout << "Terima kasih. Tetap utamakan keselamatan.\n";
            break;
        } else if (choice == 1) {
            graph.displayGraph();
        } else if (choice == 2) {
            string start = readText("Kode lokasi awal (contoh A): ");
            string goal = readText("Kode tempat tujuan (contoh F): ");
            vector<int> path = graph.bfs(start, goal);
            cout << "\nHASIL PENCARIAN BFS\n";
            printPath(graph, path);
            if (!path.empty()) cout << "Jumlah langkah: " << path.size() - 1 << "\n";
        } else if (choice == 3) {
            string start = readText("Kode lokasi awal (contoh A): ");
            string goal = readText("Kode tempat tujuan (contoh F): ");
            vector<vector<int>> paths = graph.dfs(start, goal);
            cout << "\nHASIL PENCARIAN DFS (maksimal 8 jalur)\n";
            if (paths.empty()) cout << "Tidak ditemukan jalur alternatif.\n";
            for (size_t i = 0; i < paths.size(); i++) {
                cout << "\nJalur " << i + 1 << ":\n";
                printPath(graph, paths[i]);
            }
        } else if (choice == 4) {
            addLocation(graph);
        } else if (choice == 5) {
            deleteLocation(graph);
        } else if (choice == 6) {
            searchLocation(graph);
        } else if (choice == 7) {
            addRoad(graph);
        } else if (choice == 8) {
            blockRoad(graph);
        } else {
            cout << "Menu tidak tersedia. Silakan pilih kembali.\n";
        }
    }
    return 0;
}
